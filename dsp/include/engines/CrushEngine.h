/*
 * CORRUPT_01
 * Programmable Signal Destruction Engine
 *
 * Engine: CRUSH_001
 * Hardware revision: REV_00
 *
 * Portable digital signal degradation engine.
 */

#pragma once

#include <cstddef>

namespace corrupt
{

class CrushEngine
{
public:
    static constexpr int MIN_BIT_DEPTH = 2;
    static constexpr int MAX_BIT_DEPTH = 16;
    static constexpr int DEFAULT_BIT_DEPTH = 16;

    static constexpr int MIN_HOLD_LENGTH = 1;
    static constexpr int MAX_HOLD_LENGTH = 256;
    static constexpr int DEFAULT_HOLD_LENGTH = 1;

    CrushEngine() noexcept;

    void Init(float sample_rate) noexcept;

    void Reset() noexcept;

    void SetBitDepth(int bits) noexcept;

    int GetBitDepth() const noexcept;

    void SetHoldLength(int frames) noexcept;

    int GetHoldLength() const noexcept;

    float GetSampleRate() const noexcept;

    float GetEffectiveSampleRate() const noexcept;

    float Quantize(float sample) const noexcept;

    void ProcessFrame(
        float input_left,
        float input_right,
        float& output_left,
        float& output_right) noexcept;

    void ProcessBlock(
        const float* input_left,
        const float* input_right,
        float* output_left,
        float* output_right,
        std::size_t frames) noexcept;

private:
    float sample_rate_ = 48000.0f;

    int bit_depth_ = DEFAULT_BIT_DEPTH;

    float quantization_scale_ = 32768.0f;
    float inverse_scale_ = 1.0f / 32768.0f;
    float maximum_code_ = 32767.0f;

    int hold_length_ = DEFAULT_HOLD_LENGTH;
    int hold_remaining_ = 0;

    float held_left_ = 0.0f;
    float held_right_ = 0.0f;
};

} // namespace corrupt
