#include <gtest/gtest.h>
#include "core/audio/AudioBuffer.hpp"

TEST(AudioBufferTest, PushAndConsumeData) {
    AudioBuffer buffer;
    float test_data[] = {0.1f, 0.2f, 0.3f};

    buffer.push(test_data, 3);
    std::vector<float> result = buffer.consume();

    ASSERT_EQ(result.size(), 3);

    EXPECT_FLOAT_EQ(result[0], 0.1f);
    EXPECT_FLOAT_EQ(result[2], 0.3f);
}
