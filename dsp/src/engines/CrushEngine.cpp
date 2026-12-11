/*
 * CORRUPT_01
 * CRUSH_001
 *
 * Signed uniform amplitude quantization
 * and stereo sample-and-hold processing.
 */

#include "engines/CrushEngine.h"

#include <cmath>

namespace corrupt
{

CrushEngine::CrushEngine() noexcept
{
    Init(48000.0f);
}

void CrushEngine::Init(float sample_rate) noexcept
{
    if(std::isfinite(sample_rate) && sample_rate > 0.0f)
    {
        sample_rate_ = sample_rate;
    }
    else
    {
        sample_rate_ = 48000.0f;
    }

    SetBitDepth(DEFAULT_BIT_DEPTH);
    SetHoldLength(DEFAULT_HOLD_LENGTH);

    Reset();
}

void CrushEngine::Reset() noexcept
{
    hold_remaining_ = 0;

    held_left_ = 0.0f;
    held_right_ = 0.0f;
}

void CrushEngine::SetBitDepth(int bits) noexcept
{
    if(bits < MIN_BIT_DEPTH)
    {
        bits = MIN_BIT_DEPTH;
    }

    if(bits > MAX_BIT_DEPTH)
    {
        bits = MAX_BIT_DEPTH;
    }

    const bool changed = bits != bit_depth_;

    bit_depth_ = bits;

    quantization_scale_ =
        static_cast<float>(1u << (bit_depth_ - 1));

    inverse_scale_ = 1.0f / quantization_scale_;

    maximum_code_ = quantization_scale_ - 1.0f;

    if(changed)
    {
        Reset();
    }
}

int CrushEngine::GetBitDepth() const noexcept
{
    return bit_depth_;
}

void CrushEngine::SetHoldLength(int frames) noexcept
{
    if(frames < MIN_HOLD_LENGTH)
    {
        frames = MIN_HOLD_LENGTH;
    }

    if(frames > MAX_HOLD_LENGTH)
    {
        frames = MAX_HOLD_LENGTH;
    }

    if(frames != hold_length_)
    {
        hold_length_ = frames;

        Reset();
    }
}

int CrushEngine::GetHoldLength() const noexcept
{
    return hold_length_;
}

float CrushEngine::GetSampleRate() const noexcept
{
    return sample_rate_;
}

float CrushEngine::GetEffectiveSampleRate() const noexcept
{
    return sample_rate_
        / static_cast<float>(hold_length_);
}

float CrushEngine::Quantize(float sample) const noexcept
{
    // Reject invalid floating-point input.
    if(!std::isfinite(sample))
    {
        return 0.0f;
    }

    // Restrict input to the normalized audio range.
    if(sample < -1.0f)
    {
        sample = -1.0f;
    }

    if(sample > 1.0f)
    {
        sample = 1.0f;
    }

    // Convert the sample to a signed quantization code.
    float code = std::round(
        sample * quantization_scale_);

    // Restrict the code to the selected bit depth.
    if(code < -quantization_scale_)
    {
        code = -quantization_scale_;
    }

    if(code > maximum_code_)
    {
        code = maximum_code_;
    }

    // Convert the quantized code back to float audio.
    return code * inverse_scale_;
}

void CrushEngine::ProcessFrame(
    float input_left,
    float input_right,
    float& output_left,
    float& output_right) noexcept
{
    // Capture both stereo channels simultaneously.
    if(hold_remaining_ == 0)
    {
        held_left_ = Quantize(input_left);
        held_right_ = Quantize(input_right);

        hold_remaining_ = hold_length_;
    }

    // Output the current held stereo frame.
    output_left = held_left_;
    output_right = held_right_;

    // Advance the shared capture countdown.
    --hold_remaining_;
}

void CrushEngine::ProcessBlock(
    const float* input_left,
    const float* input_right,
    float* output_left,
    float* output_right,
    std::size_t frames) noexcept
{
    for(std::size_t i = 0; i < frames; ++i)
    {
        ProcessFrame(
            input_left[i],
            input_right[i],
            output_left[i],
            output_right[i]);
    }
}

} // namespace corrupt
