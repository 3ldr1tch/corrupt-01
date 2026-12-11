/*
 * CORRUPT_01
 * Programmable Signal Destruction Engine
 *
 * Hardware revision: REV_00
 *
 * Portable signal processing pipeline.
 */

#pragma once

#include "engines/CrushEngine.h"

#include <cstddef>

namespace corrupt
{

enum class EngineType
{
    None = 0,
    Crush
};

class SignalProcessor
{
public:
    void Init(float sample_rate) noexcept;

    void Reset() noexcept;

    void SetEngine(EngineType engine) noexcept;

    EngineType GetEngine() const noexcept;

    void SetBypass(bool enabled) noexcept;

    bool GetBypass() const noexcept;

    void SetMix(float mix) noexcept;

    float GetMix() const noexcept;

    void SetCrushBitDepth(int bits) noexcept;

    int GetCrushBitDepth() const noexcept;

    void SetCrushHoldLength(int frames) noexcept;

    int GetCrushHoldLength() const noexcept;

    float GetSampleRate() const noexcept;

    void ProcessBlock(
        const float* input_left,
        const float* input_right,
        float* output_left,
        float* output_right,
        std::size_t frames) noexcept;

private:
    float sample_rate_ = 48000.0f;

    EngineType active_engine_ = EngineType::None;

    bool bypass_ = false;

    float mix_ = 1.0f;

    CrushEngine crush_;
};

} // namespace corrupt
