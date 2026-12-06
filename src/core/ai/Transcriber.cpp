#include "Transcriber.hpp"
#include <string>
#include <thread>
#include <atomic>
#include <vector>
#include <future>
#include <cstdlib>
#include <FL/Fl.H>
#include "whisper.h"

struct TranscriptionPayload {
    std::function<void(std::string, bool)> ui_callback;
    std::string text;
    bool is_partial;
};

struct ErrorPayload {
    std::function<void(std::string)> ui_callback;
    std::string error_msg;
};

struct Transcriber::Impl {
    std::string whisper_model_path;

    static constexpr float MIN_WINDOW_SECONDS = 0.5f, MAX_WINDOW_SECONDS = 2.0f;

    const size_t sample_rate, min_samples_required, max_samples_required;

    std::shared_ptr<AudioBuffer> buffer;
    std::future<whisper_context*> future_ctx;
    whisper_context* whisper_ctx = nullptr;

    std::thread worker_thread;
    std::atomic<bool> is_processing{false};

    std::function<void(std::string, bool)> on_transcribed;
    std::function<void(std::string)> on_error;

    Impl(int sr)
            : sample_rate(sr),
              min_samples_required(static_cast<size_t>(sr * 0.5f)),
              max_samples_required(static_cast<size_t>(sr * 4.0f))
        {
        const char* env_path = std::getenv("SKEJY_MODEL_PATH");
        whisper_model_path = env_path ? env_path : "ggml-tiny.en-q5_1.bin";
        future_ctx = std::async(std::launch::async, [this]() {
            whisper_context_params ctx_params = whisper_context_default_params();
            return whisper_init_from_file_with_params(whisper_model_path.c_str(), ctx_params);
        });
    }

    ~Impl() {
        if (is_processing) stop();
        if (!whisper_ctx && future_ctx.valid()) whisper_ctx = future_ctx.get();
        if (whisper_ctx) whisper_free(whisper_ctx);
    }

    void stop() {
        is_processing = false;
        if (buffer) buffer->abort_wait();
        if (worker_thread.joinable()) worker_thread.join();
    }

    bool is_model_loaded() {
        if (!whisper_ctx && future_ctx.valid()) whisper_ctx = future_ctx.get();
        if (whisper_ctx) return true;

        if (on_error) {
            std::string msg = "Model file not found at:\n" + whisper_model_path;
            auto* err = new ErrorPayload{on_error, msg};
            Fl::awake([](void* data) {
                auto* payload = static_cast<ErrorPayload*>(data);
                payload->ui_callback(payload->error_msg);
                delete payload;
            }, err);
        }

        is_processing = false;
        return false;
    }

    whisper_full_params build_whisper_params() {
        // maybe add WHISPER_SAMPLING_BEAM_SEARCH option to transcribe set forms of media ( referenced videos in notes for example )
        auto whisper_parameters = whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
        whisper_parameters.language = "en";
        whisper_parameters.print_progress = true;
        // whisper_parameters.suppress_blank = true; // doesn't remove [BLANK_AUDIO] text
        whisper_parameters.suppress_nst = true;   // removes [BLANK_AUDIO] text
        whisper_parameters.n_threads = std::min(4u, std::thread::hardware_concurrency());
        return whisper_parameters;
    }

    // extracts text, removes surplus spaces and appends necessary spaces
    std::string extract_text_from_segments() {
        int n_segments = whisper_full_n_segments(whisper_ctx);
        std::string full_text;
        const char space = ' ';
        for (int i = 0; i < n_segments; ++i) {
            std::string segment = whisper_full_get_segment_text(whisper_ctx, i);
            if (!segment.empty() && segment[0] == space) segment.erase(0, 1);
            full_text += segment + space;
        }
        return full_text;
    }

    void dispatch_text_to_ui(const std::string& text, bool is_final) {
        if (text.empty() || !on_transcribed) return;

        auto* payload = new TranscriptionPayload{on_transcribed, text, !is_final};
        Fl::awake([](void* data) {
            auto* payload = static_cast<TranscriptionPayload*>(data);
            payload->ui_callback(payload->text, payload->is_partial);
            delete payload;
        }, payload);
    }

    void worker_loop() {
        if (!is_model_loaded()) return;

        std::vector<float> sliding_window;
        whisper_full_params wparams = build_whisper_params();

        while (is_processing) {
            buffer->wait_for_data(is_processing);
            if (!is_processing) break;

            std::vector<float> new_chunk = buffer->consume();
            if (!new_chunk.empty()) {
                sliding_window.insert(sliding_window.end(), new_chunk.begin(), new_chunk.end());
            }

            if (sliding_window.size() < sample_rate * MIN_WINDOW_SECONDS) continue;

            if (whisper_full(whisper_ctx, wparams, sliding_window.data(), sliding_window.size()) == 0) {
                std::string full_text = extract_text_from_segments();
                // final means that the model is "sure" of the result and will not be changed due to no new info being added
                bool is_final = (sliding_window.size() >= sample_rate * MAX_WINDOW_SECONDS);

                dispatch_text_to_ui(full_text, is_final);

                if (is_final) sliding_window.clear();
            }
        }
    }
};

Transcriber::Transcriber(int sample_rate) : pimpl(std::make_unique<Impl>(sample_rate)) {}
Transcriber::~Transcriber() = default;
bool Transcriber::is_processing() const { return pimpl->is_processing; }

void Transcriber::start_processing(
    std::shared_ptr<AudioBuffer> buffer,
    std::function<void(std::string, bool)> on_text,
    std::function<void(std::string)> on_err
) {
    if (pimpl->is_processing) return; // cannot start what is already started, not sure if this should be an exception
    pimpl->buffer = buffer;
    pimpl->on_transcribed = on_text;
    pimpl->on_error = on_err;
    pimpl->is_processing = true;
    pimpl->worker_thread = std::thread(&Impl::worker_loop, pimpl.get());
}

void Transcriber::stop_processing() {
    if (pimpl->is_processing) pimpl->stop();
}
