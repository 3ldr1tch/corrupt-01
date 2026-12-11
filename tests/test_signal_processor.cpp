/*
 * CORRUPT_01
 * Portable DSP Pipeline Verification
 *
 * Hardware revision: REV_00
 *
 * Integration tests for engine selection,
 * wet/dry mixing, bypass and processing state.
 */

#include "SignalProcessor.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace
{
constexpr int MIN_HOLD =
    corrupt::CrushEngine::MIN_HOLD_LENGTH;

constexpr int MAX_HOLD =
    corrupt::CrushEngine::MAX_HOLD_LENGTH;

constexpr std::size_t TEST_FRAMES =
    MAX_HOLD * 4 + 1;

constexpr std::size_t BLOCK_SIZE = 48;

int passed = 0;
int failed = 0;

void Check(bool condition, const char* description)
{
    if(condition)
    {
        ++passed;
        std::cout << "[PASS] " << description << '\n';
    }
    else
    {
        ++failed;
        std::cerr << "[FAIL] " << description << '\n';
    }
}

void TestInitialization()
{
    corrupt::SignalProcessor processor;

    processor.Init(44100.0f);

    Check(
        processor.GetSampleRate() == 44100.0f,
        "Sample rate initialization");

    Check(
        processor.GetEngine()
            == corrupt::EngineType::None,
        "Default engine is None");

    Check(
        !processor.GetBypass(),
        "Default bypass disabled");

    Check(
        processor.GetMix() == 1.0f,
        "Default mix is fully wet");

    Check(
        processor.GetCrushBitDepth() == 16,
        "Default CRUSH bit depth");

    Check(
        processor.GetCrushHoldLength() == 1,
        "Default CRUSH hold length");

    processor.Init(-1.0f);

    Check(
        processor.GetSampleRate() == 48000.0f,
        "Invalid sample rate fallback");

    processor.Init(
        std::numeric_limits<float>::quiet_NaN());

    Check(
        processor.GetSampleRate() == 48000.0f,
        "Nonfinite sample rate fallback");
}

void TestPassthrough()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    constexpr std::size_t frames = 8;

    const std::array<float, frames> left = {
        0.0f, 0.25f, 0.5f, 1.0f,
        -0.25f, -0.5f, -1.0f, 0.0f
    };

    const std::array<float, frames> right = {
        1.0f, 0.5f, 0.25f, 0.0f,
        -1.0f, -0.5f, -0.25f, 0.0f
    };

    std::array<float, frames> out_left{};
    std::array<float, frames> out_right{};

    processor.ProcessBlock(
        left.data(),
        right.data(),
        out_left.data(),
        out_right.data(),
        frames);

    Check(
        left == out_left,
        "Exact left channel passthrough");

    Check(
        right == out_right,
        "Exact right channel passthrough");
}

void TestEngineSelection()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    processor.SetEngine(
        corrupt::EngineType::Crush);

    Check(
        processor.GetEngine()
            == corrupt::EngineType::Crush,
        "CRUSH engine selection");

    processor.SetEngine(
        static_cast<corrupt::EngineType>(999));

    Check(
        processor.GetEngine()
            == corrupt::EngineType::None,
        "Invalid engine falls back to None");
}

void TestParameterBounds()
{
    corrupt::SignalProcessor processor;

    processor.SetMix(-1.0f);

    Check(
        processor.GetMix() == 0.0f,
        "Minimum mix clamp");

    processor.SetMix(2.0f);

    Check(
        processor.GetMix() == 1.0f,
        "Maximum mix clamp");

    processor.SetMix(0.5f);

    Check(
        processor.GetMix() == 0.5f,
        "Valid partial mix");

    processor.SetMix(
        std::numeric_limits<float>::quiet_NaN());

    Check(
        processor.GetMix() == 0.0f,
        "NaN mix falls back to dry");

    processor.SetMix(
        std::numeric_limits<float>::infinity());

    Check(
        processor.GetMix() == 0.0f,
        "Infinite mix falls back to dry");

    processor.SetCrushBitDepth(-1);

    Check(
        processor.GetCrushBitDepth() == 2,
        "Minimum CRUSH bit depth clamp");

    processor.SetCrushBitDepth(100);

    Check(
        processor.GetCrushBitDepth() == 16,
        "Maximum CRUSH bit depth clamp");

    processor.SetCrushHoldLength(-1);

    Check(
        processor.GetCrushHoldLength() == 1,
        "Minimum CRUSH hold clamp");

    processor.SetCrushHoldLength(MAX_HOLD + 1);

Check(
    processor.GetCrushHoldLength() == MAX_HOLD,
    "Maximum CRUSH hold clamp");
}

void TestWetDryMixing()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetCrushBitDepth(2);
    processor.SetCrushHoldLength(1);

    constexpr std::size_t frames = 4;

    const std::array<float, frames> left = {
        0.125f, 0.375f, 0.875f, -0.875f
    };

    const std::array<float, frames> right = {
        -0.125f, -0.375f, -0.875f, 0.875f
    };

    const std::array<float, frames> wet_left = {
        0.0f, 0.5f, 0.5f, -1.0f
    };

    const std::array<float, frames> wet_right = {
        0.0f, -0.5f, -1.0f, 0.5f
    };

    const std::array<float, frames> half_left = {
        0.0625f, 0.4375f, 0.6875f, -0.9375f
    };

    const std::array<float, frames> half_right = {
        -0.0625f, -0.4375f, -0.9375f, 0.6875f
    };

    std::array<float, frames> out_left{};
    std::array<float, frames> out_right{};

    processor.SetMix(0.0f);

    processor.ProcessBlock(
        left.data(), right.data(),
        out_left.data(), out_right.data(),
        frames);

    Check(
        out_left == left && out_right == right,
        "Zero mix preserves exact dry stereo");

    processor.SetMix(1.0f);

    processor.ProcessBlock(
        left.data(), right.data(),
        out_left.data(), out_right.data(),
        frames);

    Check(
        out_left == wet_left,
        "Full wet left channel");

    Check(
        out_right == wet_right,
        "Full wet right channel");

    processor.SetMix(0.5f);

    processor.ProcessBlock(
        left.data(), right.data(),
        out_left.data(), out_right.data(),
        frames);

    Check(
        out_left == half_left,
        "50 percent wet left channel");

    Check(
        out_right == half_right,
        "50 percent wet right channel");
}

void TestBypassAndState()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetCrushBitDepth(4);
    processor.SetCrushHoldLength(MAX_HOLD);

    float input_left = 0.5f;
    float input_right = -0.5f;

    float output_left = 0.0f;
    float output_right = 0.0f;

    auto Process = [&]()
    {
        processor.ProcessBlock(
            &input_left,
            &input_right,
            &output_left,
            &output_right,
            1);
    };

    Process();

    Check(
        output_left == 0.5f
            && output_right == -0.5f,
        "Initial CRUSH frame capture");

    input_left = 0.25f;
    input_right = -0.25f;

    Process();

    Check(
        output_left == 0.5f
            && output_right == -0.5f,
        "CRUSH state persists across blocks");

    processor.SetBypass(true);

    Process();

    Check(
        processor.GetBypass()
            && output_left == input_left
            && output_right == input_right,
        "Bypass preserves exact dry output");

    processor.SetBypass(false);

    Process();

    Check(
        !processor.GetBypass()
            && output_left == 0.25f
            && output_right == -0.25f,
        "Bypass disengagement captures fresh frame");

    processor.SetEngine(
        corrupt::EngineType::None);

    input_left = 0.375f;
    input_right = -0.375f;

    Process();

    Check(
        output_left == input_left
            && output_right == input_right,
        "Engine None restores passthrough");

    processor.SetEngine(
        corrupt::EngineType::Crush);

    Process();

    Check(
        output_left == 0.375f
            && output_right == -0.375f,
        "Engine selection resets capture state");

        Check(
        processor.GetCrushBitDepth() == 4
            && processor.GetCrushHoldLength() == MAX_HOLD,
        "Engine switching preserves parameters");

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetBypass(false);

    input_left = 0.125f;
    input_right = -0.125f;

    Process();

    Check(
        output_left == 0.375f
            && output_right == -0.375f,
        "Unchanged engine and bypass preserve state");

    processor.Reset();

    Process();

    Check(
        output_left == 0.125f
            && output_right == -0.125f,
        "Explicit reset captures fresh frame");
}

void TestDryMixStateAdvancement()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetCrushBitDepth(4);
    processor.SetCrushHoldLength(3);
    processor.SetMix(0.0f);

    const std::array<float, 2> left = {
        0.5f, 0.25f
    };

    const std::array<float, 2> right = {
        -0.5f, -0.25f
    };

    std::array<float, 2> out_left{};
    std::array<float, 2> out_right{};

    processor.ProcessBlock(
        left.data(), right.data(),
        out_left.data(), out_right.data(),
        2);

    Check(
        out_left == left && out_right == right,
        "Dry mix remains transparent during hold");

    processor.SetMix(1.0f);

    const float input_left = 0.125f;
    const float input_right = -0.125f;

    float output_left = 0.0f;
    float output_right = 0.0f;

    processor.ProcessBlock(
        &input_left, &input_right,
        &output_left, &output_right,
        1);

    Check(
        output_left == 0.5f
            && output_right == -0.5f,
        "Dry mix advances internal hold state");

    processor.ProcessBlock(
        &input_left, &input_right,
        &output_left, &output_right,
        1);

    Check(
        output_left == 0.125f
            && output_right == -0.125f,
        "Capture timing preserved across mix changes");
}

void TestInPlaceProcessing()
{
    constexpr std::size_t frames = 8;

    const std::array<float, frames> left = {
        0.125f, 0.25f, 0.375f, 0.5f,
        0.625f, 0.75f, 0.875f, 1.0f
    };

    const std::array<float, frames> right = {
        -0.125f, -0.25f, -0.375f, -0.5f,
        -0.625f, -0.75f, -0.875f, -1.0f
    };

    corrupt::SignalProcessor reference;
    corrupt::SignalProcessor inplace;

    reference.Init(48000.0f);
    inplace.Init(48000.0f);

    reference.SetEngine(
        corrupt::EngineType::Crush);

    inplace.SetEngine(
        corrupt::EngineType::Crush);

    reference.SetCrushBitDepth(3);
    inplace.SetCrushBitDepth(3);

    reference.SetCrushHoldLength(3);
    inplace.SetCrushHoldLength(3);

    reference.SetMix(0.5f);
    inplace.SetMix(0.5f);

    std::array<float, frames> out_left{};
    std::array<float, frames> out_right{};

    auto inplace_left = left;
    auto inplace_right = right;

    reference.ProcessBlock(
        left.data(), right.data(),
        out_left.data(), out_right.data(),
        frames);

    inplace.ProcessBlock(
        inplace_left.data(),
        inplace_right.data(),
        inplace_left.data(),
        inplace_right.data(),
        frames);

    Check(
        inplace_left == out_left,
        "In-place left channel processing");

    Check(
        inplace_right == out_right,
        "In-place right channel processing");
}

void TestStereoIsolation()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetCrushBitDepth(2);
    processor.SetCrushHoldLength(2);

    const std::array<float, 4> left = {
        0.5f, 0.25f, -0.5f, -0.25f
    };

    const std::array<float, 4> silence{};

    std::array<float, 4> out_left{};
    std::array<float, 4> out_right{};

    processor.ProcessBlock(
        left.data(), silence.data(),
        out_left.data(), out_right.data(),
        4);

    Check(
        out_right == silence,
        "No left-to-right crosstalk");

    processor.Reset();

    processor.ProcessBlock(
        silence.data(), left.data(),
        out_left.data(), out_right.data(),
        4);

    Check(
        out_left == silence,
        "No right-to-left crosstalk");
}

void TestBlockIndependence()
{
    constexpr std::size_t frames = TEST_FRAMES;

    std::array<float, frames> left{};
    std::array<float, frames> right{};

    for(std::size_t i = 0; i < frames; ++i)
    {
        left[i] =
            static_cast<float>(i % 31) / 32.0f;

        right[i] =
            -static_cast<float>(i % 23) / 32.0f;
    }

    bool valid = true;

    for(int hold = MIN_HOLD; hold <= MAX_HOLD; ++hold)
    {
        corrupt::SignalProcessor continuous;
        corrupt::SignalProcessor segmented;

        continuous.Init(48000.0f);
        segmented.Init(48000.0f);

        continuous.SetEngine(
            corrupt::EngineType::Crush);

        segmented.SetEngine(
            corrupt::EngineType::Crush);

        continuous.SetCrushBitDepth(4);
        segmented.SetCrushBitDepth(4);

        continuous.SetCrushHoldLength(hold);
        segmented.SetCrushHoldLength(hold);

        continuous.SetMix(0.375f);
        segmented.SetMix(0.375f);

        std::array<float, frames> full_left{};
        std::array<float, frames> full_right{};

        std::array<float, frames> split_left{};
        std::array<float, frames> split_right{};

        continuous.ProcessBlock(
            left.data(), right.data(),
            full_left.data(), full_right.data(),
            frames);

        std::size_t offset = 0;

        while(offset < frames)
        {
            const std::size_t block =
                std::min(BLOCK_SIZE, frames - offset);

            segmented.ProcessBlock(
                left.data() + offset,
                right.data() + offset,
                split_left.data() + offset,
                split_right.data() + offset,
                block);

            offset += block;
        }

        if(offset != frames
            || full_left != split_left
            || full_right != split_right)
        {
            valid = false;
        }
    }

    Check(
        valid,
        "Integrated block independence at all hold lengths");
}


void TestNonfiniteInput()
{
    corrupt::SignalProcessor processor;
    processor.Init(48000.0f);

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetMix(0.5f);

    const float left =
        std::numeric_limits<float>::quiet_NaN();

    const float right =
        std::numeric_limits<float>::infinity();

    float out_left = 1.0f;
    float out_right = 1.0f;

    processor.ProcessBlock(
        &left, &right,
        &out_left, &out_right,
        1);

    Check(
        out_left == 0.0f && out_right == 0.0f,
        "Active mix sanitizes nonfinite input");

    processor.SetMix(0.0f);

    processor.ProcessBlock(
        &left, &right,
        &out_left, &out_right,
        1);

    Check(
        std::isnan(out_left)
            && std::isinf(out_right),
        "Exact dry path preserves nonfinite input");
}

void TestReinitialization()
{
    corrupt::SignalProcessor processor;

    processor.SetEngine(
        corrupt::EngineType::Crush);

    processor.SetBypass(true);
    processor.SetMix(0.25f);
    processor.SetCrushBitDepth(2);
    processor.SetCrushHoldLength(64);

    processor.Init(96000.0f);

    Check(
        processor.GetSampleRate() == 96000.0f
            && processor.GetEngine()
                == corrupt::EngineType::None
            && !processor.GetBypass()
            && processor.GetMix() == 1.0f
            && processor.GetCrushBitDepth() == 16
            && processor.GetCrushHoldLength() == 1,
        "Reinitialization restores default configuration");
}

} // namespace

int main()
{
    std::cout
        << "CORRUPT_01 // DSP INTEGRATION TEST\n"
        << "=================================\n\n";

    TestInitialization();
    TestPassthrough();
    TestEngineSelection();
    TestParameterBounds();
    TestWetDryMixing();
    TestBypassAndState();
    TestDryMixStateAdvancement();
    TestInPlaceProcessing();
    TestStereoIsolation();
    TestBlockIndependence();
    TestNonfiniteInput();
    TestReinitialization();

    std::cout
        << "\n=================================\n"
        << "Passed: " << passed << '\n'
        << "Failed: " << failed << '\n'
        << "Total:  " << passed + failed << '\n';

    if(failed != 0)
    {
        return EXIT_FAILURE;
    }

    std::cout
        << "\nAll DSP integration tests passed.\n";

    return EXIT_SUCCESS;
}
