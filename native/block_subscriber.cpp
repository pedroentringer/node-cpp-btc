#include "block_subscriber.h"

#include "parsers/block_parser.h"
#include <cstring>
#include <iostream>

BlockSubscriber::BlockSubscriber(std::string endpoint, BlockHandler handler)
    : endpoint_(std::move(endpoint)),
      handler_(std::move(handler)),
      running_(false),
      context_(1),
      socket_(context_, zmq::socket_type::sub) {}

BlockSubscriber::~BlockSubscriber() {
    Stop();
}

void BlockSubscriber::Start() {
    if (running_) return;

    running_ = true;
    worker_ = std::thread(&BlockSubscriber::WorkerLoop, this);
}

void BlockSubscriber::Stop() {
    if (!running_) return;

    running_ = false;

    try {
        socket_.close();
    } catch (...) {}

    if (worker_.joinable()) {
        worker_.join();
    }
}

void BlockSubscriber::WorkerLoop() {
    try {
        socket_.set(zmq::sockopt::subscribe, std::string("rawblock"));
        socket_.connect(endpoint_);

        while (running_) {
            zmq::message_t topicFrame;
            zmq::message_t payloadFrame;

            auto ok1 = socket_.recv(topicFrame, zmq::recv_flags::none);
            if (!ok1.has_value()) {
                if (!running_) break;
                continue;
            }

            auto ok2 = socket_.recv(payloadFrame, zmq::recv_flags::none);
            if (!ok2.has_value()) {
                if (!running_) break;
                continue;
            }

            bool more = payloadFrame.more();
            while (more) {
                zmq::message_t extra;
                auto extraOk = socket_.recv(extra, zmq::recv_flags::none);
                if (!extraOk.has_value()) {
                    if (!running_) break;
                    std::cerr << "[BlockSubscriber] Failed to drain extra frame\n";
                    continue;
                }
                more = extra.more();
            }

            std::vector<uint8_t> blockData(payloadFrame.size());
            std::memcpy(blockData.data(), payloadFrame.data(), payloadFrame.size());

            try {
                auto parsed = std::make_unique<ParsedBlock>(ParseBlock(blockData));
                if (handler_) {
                    handler_(std::move(parsed));
                }
            } catch (const std::exception& ex) {
                std::cerr << "[BlockSubscriber] ParseBlock error: " << ex.what() << std::endl;
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "[BlockSubscriber] Exception in worker: " << ex.what() << std::endl;
    } catch (...) {
        std::cerr << "[BlockSubscriber] Unknown exception in worker" << std::endl;
    }
}
