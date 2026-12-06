#pragma once
#include <vector>
#include <mutex>
#include <atomic>
#include <condition_variable>

/*
 * AudioBuffer
 * Used for read/write storage of pcm data from VoiceNotes
 * Miniaudio inserts microphone data and Whisper reads it.
 */
struct AudioBuffer {
    std::mutex mtx;
    std::vector<float> pcm_data;
    std::condition_variable pcm_data_pushed;

    // Miniaudio fills this from microphone
    void push(const float* data, size_t frames) {
        std::lock_guard<std::mutex> lock(mtx);
        pcm_data.insert(pcm_data.end(), data, data + frames);
        pcm_data_pushed.notify_one();
    }

    // Whisper reads this for transcription, move is used to not copy current text
    std::vector<float> consume() {
        std::lock_guard<std::mutex> lock(mtx);
        std::vector<float> chunk = std::move(pcm_data);
        return chunk;
    }

    void wait_for_data(const std::atomic<bool>& is_processing) {
        std::unique_lock<std::mutex> lock(mtx);
        pcm_data_pushed.wait(lock, [this, &is_processing]() {
            return !pcm_data.empty() || !is_processing.load();
        });
    }

    // Used by stop() to unblock a Transcriber with no audio data
    void abort_wait() {
        pcm_data_pushed.notify_all();
    }
};
