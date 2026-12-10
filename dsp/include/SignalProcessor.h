#pragma once

#include <cstddef>

namespace corrupt
{

class SignalProcessor
{
public:
    void Init(float sample_rate)
    {
        sample_rate_ = sample_rate;
    }

    void ProcessBlock(
        const float* input_left,
        const float* input_right,
        float* output_left,
        float* output_right,
        std::size_t frames)
    {
        for(std::size_t i = 0; i < frames; ++i)
        {
            output_left[i]  = input_left[i];
            output_right[i] = input_right[i];
        }
    }

    float GetSampleRate() const
    {
        return sample_rate_;
    }

private:
    float sample_rate_ = 48000.0f;
};

} // namespace corrupt
