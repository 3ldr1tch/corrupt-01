/*
 * CORRUPT_01
 * Portable signal processing pipeline.
 *
 * Hardware revision: REV_00
 */

#include "SignalProcessor.h"

#include <cmath>

namespace corrupt
{

void SignalProcessor::Init(float sample_rate) noexcept
{
    if(std::isfinite(sample_rate) && sample_rate > 0.0f)
    {
        sample_rate_ = sample_rate;
    }
    else
    {
        sample_rate_ = 48000.0f;
    }

    active_engine_ = EngineType::None;

    bypass_ = false;

    mix_ = 1.0f;

    crush_.Init(sample_rate_);
}

void SignalProcessor::Reset() noexcept
{
    crush_.Reset();
}

void SignalProcessor::SetEngine(
    EngineType engine) noexcept
{
    switch(engine)
    {
        case EngineType::None:
        case EngineType::Crush:
            break;

        default:
            engine = EngineType::None;
            break;
    }

    if(engine != active_engine_)
    {
        active_engine_ = engine;

        Reset();
    }
}

EngineType SignalProcessor::GetEngine() const noexcept
{
    return active_engine_;
}

void SignalProcessor::SetBypass(bool enabled) noexcept
{
    if(enabled != bypass_)
    {
        bypass_ = enabled;

        Reset();
    }
}

bool SignalProcessor::GetBypass() const noexcept
{
    return bypass_;
}

void SignalProcessor::SetMix(float mix) noexcept
{
    if(!std::isfinite(mix))
    {
        mix = 0.0f;
    }

    if(mix < 0.0f)
    {
        mix = 0.0f;
    }

    if(mix > 1.0f)
    {
        mix = 1.0f;
    }

    mix_ = mix;
}

float SignalProcessor::GetMix() const noexcept
{
    return mix_;
}

void SignalProcessor::SetCrushBitDepth(
    int bits) noexcept
{
    crush_.SetBitDepth(bits);
}

int SignalProcessor::GetCrushBitDepth() const noexcept
{
    return crush_.GetBitDepth();
}

void SignalProcessor::SetCrushHoldLength(
    int frames) noexcept
{
    crush_.SetHoldLength(frames);
}

int SignalProcessor::GetCrushHoldLength() const noexcept
{
    return crush_.GetHoldLength();
}

float SignalProcessor::GetSampleRate() const noexcept
{
    return sample_rate_;
}

void SignalProcessor::ProcessBlock(
    const float* input_left,
    const float* input_right,
    float* output_left,
    float* output_right,
    std::size_t frames) noexcept
{
    // Transparent signal path.
    if(bypass_ || active_engine_ == EngineType::None)
    {
        for(std::size_t i = 0; i < frames; ++i)
        {
            const float dry_left = input_left[i];
            const float dry_right = input_right[i];

            output_left[i] = dry_left;
            output_right[i] = dry_right;
        }

        return;
    }

    const float dry_gain = 1.0f - mix_;

    for(std::size_t i = 0; i < frames; ++i)
    {
        const float dry_left = input_left[i];
        const float dry_right = input_right[i];

        float wet_left = 0.0f;
        float wet_right = 0.0f;

        switch(active_engine_)
        {
            case EngineType::Crush:
                crush_.ProcessFrame(
                    dry_left,
                    dry_right,
                    wet_left,
                    wet_right);
                break;

            default:
                wet_left = dry_left;
                wet_right = dry_right;
                break;
        }

        // Preserve exact dry output while advancing
        // the selected engine's internal state.
        if(mix_ == 0.0f)
        {
            output_left[i] = dry_left;
            output_right[i] = dry_right;

            continue;
        }

        // Avoid unnecessary arithmetic at full wet.
        if(mix_ == 1.0f)
        {
            output_left[i] = wet_left;
            output_right[i] = wet_right;

            continue;
        }

        // Sanitize nonfinite dry samples only when
        // performing an active wet/dry blend.
        const float safe_left =
            std::isfinite(dry_left)
                ? dry_left
                : 0.0f;

        const float safe_right =
            std::isfinite(dry_right)
                ? dry_right
                : 0.0f;

        output_left[i] =
            safe_left * dry_gain
            + wet_left * mix_;

        output_right[i] =
            safe_right * dry_gain
            + wet_right * mix_;
    }
}

} // namespace corrupt
