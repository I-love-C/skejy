#pragma once
#include <memory>
#include "AudioBuffer.hpp"

class Microphone {
public:
    Microphone();
    ~Microphone();

    bool start(std::shared_ptr<AudioBuffer> buffer);
    void stop();
    bool is_recording() const;
    static const int SAMPLE_RATE = 16000;

private:
    struct Impl;
    std::unique_ptr<Impl> pimpl;
};
