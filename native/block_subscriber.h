#pragma once

#include "types.h"

#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <thread>

#include <zmq.hpp>

class BlockSubscriber {
public:
    using BlockHandler = std::function<void(std::unique_ptr<ParsedBlock>)>;

    BlockSubscriber(std::string endpoint, BlockHandler handler);
    ~BlockSubscriber();

    void Start();
    void Stop();
    bool IsRunning() const { return running_; }

private:
    void WorkerLoop();

    std::string endpoint_;
    BlockHandler handler_;
    std::atomic<bool> running_;
    std::thread worker_;
    zmq::context_t context_;
    zmq::socket_t socket_;
};
