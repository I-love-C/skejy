#include <gtest/gtest.h>
#include "core/ai/Transcriber.hpp"
#include "core/audio/AudioBuffer.hpp"

#include "miniaudio.h"

#include <future>
#include <vector>
#include <string>
#include <chrono>

std::vector<float> load_test_wav(const std::string& filepath) {
    ma_decoder decoder;
    ma_decoder_config config = ma_decoder_config_init(ma_format_f32, 1, 16000);

    if (ma_decoder_init_file(filepath.c_str(), &config, &decoder) != MA_SUCCESS) {
        return {};
    }

    std::vector<float> pcm_data;
    float chunk[4096];
    ma_uint64 frames_read = 0;

    while (ma_decoder_read_pcm_frames(&decoder, chunk, 4096, &frames_read) == MA_SUCCESS && frames_read > 0) {
        pcm_data.insert(pcm_data.end(), chunk, chunk + frames_read);
    }

    ma_decoder_uninit(&decoder);
    return pcm_data;
}

TEST(TranscriberTest, ProcessesPreFilledBuffer) {
    std::vector<float> pcm_data = load_test_wav("assets/test.wav");
    ASSERT_FALSE(pcm_data.empty()) << "Failed to load test.wav";

    auto buffer = std::make_shared<AudioBuffer>();
    buffer->push(pcm_data.data(), pcm_data.size());
    Transcriber transcriber(16000);

    std::promise<std::string> transcription_promise;
    std::future<std::string> transcription_future = transcription_promise.get_future();

    auto on_transcribed = [&transcription_promise](std::string text, bool is_partial) {
        if (!is_partial) {
            transcription_promise.set_value(text);
        }
    };

    auto on_error = [](std::string err) { FAIL() << "Transcriber threw an error: " << err; };

    transcriber.start_processing(buffer, on_transcribed, on_error);

    std::future_status status = transcription_future.wait_for(std::chrono::seconds(5));
    ASSERT_EQ(status, std::future_status::ready) << "Transcriber took too long to process";

    std::string result = transcription_future.get();
    EXPECT_NE(result.find("The Fettness GrandPacer test is a multi-stage aerobic capacity test that progressively gets more difficult as it continues."), std::string::npos)
        << "Actual output was: " << result;

    transcriber.stop_processing();
}
