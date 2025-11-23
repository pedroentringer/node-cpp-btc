#include <napi.h>

#include <iostream>
#include <memory>
#include <string>

#include "block_subscriber.h"
#include "js_conversion.h"

class NodeZmqIndexer : public Napi::ObjectWrap<NodeZmqIndexer> {
public:
    static Napi::Object Init(Napi::Env env, Napi::Object exports) {
        Napi::Function func = DefineClass(
            env,
            "ZmqIndexer",
            {
                InstanceMethod("start", &NodeZmqIndexer::Start),
                InstanceMethod("stop", &NodeZmqIndexer::Stop)
            }
        );

        constructor = Napi::Persistent(func);
        constructor.SuppressDestruct();
        exports.Set("ZmqIndexer", func);
        return exports;
    }

    NodeZmqIndexer(const Napi::CallbackInfo& info)
        : Napi::ObjectWrap<NodeZmqIndexer>(info) {
        Napi::Env env = info.Env();

        if (info.Length() < 1 || !info[0].IsString()) {
            Napi::TypeError::New(env, "Expected endpoint string as first argument")
                .ThrowAsJavaScriptException();
            return;
        }

        endpoint_ = info[0].As<Napi::String>().Utf8Value();
    }

    ~NodeZmqIndexer() {
        StopInternal();
    }

private:
    static Napi::FunctionReference constructor;

    std::string endpoint_;
    std::unique_ptr<BlockSubscriber> subscriber_;
    Napi::ThreadSafeFunction tsfn_;

    void Start(const Napi::CallbackInfo& info) {
        Napi::Env env = info.Env();

        if (info.Length() < 1 || !info[0].IsFunction()) {
            Napi::TypeError::New(env, "Expected a callback function")
                .ThrowAsJavaScriptException();
            return;
        }

        if (subscriber_ && subscriber_->IsRunning()) {
            Napi::Error::New(env, "Indexer already running")
                .ThrowAsJavaScriptException();
            return;
        }

        Napi::Function jsCallback = info[0].As<Napi::Function>();

        tsfn_ = Napi::ThreadSafeFunction::New(
            env,
            jsCallback,
            "BlockCallback",
            0,
            1
        );

        auto handler = [this](std::unique_ptr<ParsedBlock> blk) {
            napi_status status = tsfn_.BlockingCall(
                blk.release(),
                [](Napi::Env env, Napi::Function jsCallback, ParsedBlock* blockPtr) {
                    Napi::Object jsBlock = BlockToJsObject(env, *blockPtr);
                    jsCallback.Call({ jsBlock });
                    delete blockPtr;
                }
            );

            if (status != napi_ok) {
                std::cerr << "[NodeZmqIndexer] ThreadSafeFunction error, stopping worker" << std::endl;
            }
        };

        subscriber_ = std::make_unique<BlockSubscriber>(endpoint_, handler);
        subscriber_->Start();
    }

    void Stop(const Napi::CallbackInfo&) {
        StopInternal();
    }

    void StopInternal() {
        if (subscriber_) {
            subscriber_->Stop();
            subscriber_.reset();
        }

        if (tsfn_) {
            tsfn_.Release();
        }
    }
};

Napi::FunctionReference NodeZmqIndexer::constructor;

Napi::Object InitAll(Napi::Env env, Napi::Object exports) {
    return NodeZmqIndexer::Init(env, exports);
}

NODE_API_MODULE(indexer, InitAll)
