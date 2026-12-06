#include "Microphone.hpp"
#include "miniaudio.h"
#include <atomic>

struct Microphone::Impl {
    ma_device device;
    static const int CAPTURE_CHANNEL_COUNT = 1;

    bool audio_initialized = false;
    std::atomic<bool> is_recording{false};
    std::shared_ptr<AudioBuffer> buffer;

    ~Impl() {
        if (is_recording) stop();
    }

    static void data_callback(ma_device* pDevice, void* /* not needed, insane I can comment this out */, const void* pInput, ma_uint32 frameCount) {
        if (!pInput) return;
        auto* shared_buf = static_cast<AudioBuffer*>(pDevice->pUserData);
        shared_buf->push(static_cast<const float*>(pInput), frameCount);
    }

    bool start(std::shared_ptr<AudioBuffer> new_buffer) {
        if (is_recording) return false;
        buffer = new_buffer;

        ma_device_config deviceConfig = ma_device_config_init(ma_device_type_capture);
        deviceConfig.capture.format   = ma_format_f32;
        deviceConfig.capture.channels = CAPTURE_CHANNEL_COUNT;
        deviceConfig.sampleRate       = SAMPLE_RATE;
        deviceConfig.dataCallback     = data_callback;
        deviceConfig.pUserData        = buffer.get();

        if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
            return false;
        }

        audio_initialized = true;
        is_recording = true;
        buffer->consume();

        ma_device_start(&device);
        return true;
    }

    void stop() {
        is_recording = false;
        if (audio_initialized) {
            ma_device_uninit(&device);
            audio_initialized = false;
        }
    }
};


Microphone::Microphone() : pimpl(std::make_unique<Impl>()) {}
Microphone::~Microphone() = default;

bool Microphone::is_recording() const { return pimpl->is_recording; }
bool Microphone::start(std::shared_ptr<AudioBuffer> buffer) { return pimpl->start(buffer); }
void Microphone::stop() { pimpl->stop(); }
