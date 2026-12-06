#pragma once
#include <memory>
#include <string>
#include <functional>
#include "../audio/AudioBuffer.hpp"

class Transcriber {
public:
    Transcriber(int sample_rate = 16000);
    ~Transcriber();

    void start_processing(
        std::shared_ptr<AudioBuffer> buffer,
        std::function<void(std::string text, bool is_partial)> on_transcribed,
        std::function<void(std::string error)> on_error
    );
    void stop_processing();
    bool is_processing() const;

private:
    struct Impl;
    std::unique_ptr<Impl> pimpl;
};
