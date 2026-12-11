/*
 * CORRUPT_01
 * CRUSH_001 Sample-and-Hold Verification
 *
 * Hardware revision: REV_00
 */

#include "engines/CrushEngine.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>

namespace
{

using corrupt::CrushEngine;

constexpr int MIN_HOLD = CrushEngine::MIN_HOLD_LENGTH;
constexpr int MAX_HOLD = CrushEngine::MAX_HOLD_LENGTH;

constexpr std::size_t TEST_FRAMES = MAX_HOLD * 4 + 1;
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

void TestParameters()
{
    CrushEngine engine;

    Check(
        engine.GetHoldLength() == 1,
        "Default hold length");

    engine.SetHoldLength(8);

    Check(
        engine.GetHoldLength() == 8,
        "Valid hold length selection");

    Check(
        engine.GetEffectiveSampleRate() == 6000.0f,
        "Effective sample rate calculation");

    engine.SetHoldLength(-10);

    Check(
        engine.GetHoldLength() == MIN_HOLD,
        "Minimum hold length clamp");

    engine.SetHoldLength(MAX_HOLD);

    Check(
        engine.GetHoldLength() == MAX_HOLD,
        "Maximum hold length selection");

    engine.SetHoldLength(MAX_HOLD + 1);

    Check(
        engine.GetHoldLength() == MAX_HOLD,
        "Maximum hold length clamp");

    Check(
        engine.GetEffectiveSampleRate() == 187.5f,
        "Minimum effective sample rate");

    engine.Init(44100.0f);

    Check(
        engine.GetHoldLength() == 1,
        "Initialization restores default hold");

    engine.SetHoldLength(4);

    Check(
        engine.GetEffectiveSampleRate() == 11025.0f,
        "Effective rate at alternate sample rate");
}

void TestStereoHold()
{
    CrushEngine engine;

    engine.SetBitDepth(4);
    engine.SetHoldLength(3);

    constexpr std::size_t frames = 8;

    const std::array<float, frames> left = {
        0.125f, 0.25f, 0.375f, 0.5f,
        0.625f, 0.75f, -0.125f, -0.25f
    };

    const std::array<float, frames> right = {
        -0.125f, -0.25f, -0.375f, -0.5f,
        -0.625f, -0.75f, 0.125f, 0.25f
    };

    const std::array<float, frames> expected_left = {
        0.125f, 0.125f, 0.125f,
        0.5f, 0.5f, 0.5f,
        -0.125f, -0.125f
    };

    const std::array<float, frames> expected_right = {
        -0.125f, -0.125f, -0.125f,
        -0.5f, -0.5f, -0.5f,
        0.125f, 0.125f
    };

    std::array<float, frames> output_left{};
    std::array<float, frames> output_right{};

    engine.ProcessBlock(
        left.data(),
        right.data(),
        output_left.data(),
        output_right.data(),
        frames);

    Check(
        output_left == expected_left,
        "Left channel hold sequence");

    Check(
        output_right == expected_right,
        "Right channel hold sequence");
}

void TestAllHoldLengths()
{
    bool valid = true;

    for(int hold = MIN_HOLD; hold <= MAX_HOLD; ++hold)
    {
        CrushEngine engine;

        engine.SetBitDepth(8);
        engine.SetHoldLength(hold);

        for(int i = 0;
            i < static_cast<int>(TEST_FRAMES);
            ++i)
        {
            const float left =
                static_cast<float>((i % 127) + 1)
                / 128.0f;

            const float right = -left;

            float out_left = 0.0f;
            float out_right = 0.0f;

            engine.ProcessFrame(
                left,
                right,
                out_left,
                out_right);

            const int capture_index =
                (i / hold) * hold;

            const float expected =
                static_cast<float>(
                    (capture_index % 127) + 1)
                / 128.0f;

            if(out_left != expected
                || out_right != -expected)
            {
                valid = false;
            }
        }
    }

    Check(
        valid,
        "Correct timing at all supported hold lengths");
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
        CrushEngine continuous;
        CrushEngine segmented;

        continuous.SetBitDepth(6);
        segmented.SetBitDepth(6);

        continuous.SetHoldLength(hold);
        segmented.SetHoldLength(hold);

        std::array<float, frames> full_left{};
        std::array<float, frames> full_right{};

        std::array<float, frames> split_left{};
        std::array<float, frames> split_right{};

        continuous.ProcessBlock(
            left.data(),
            right.data(),
            full_left.data(),
            full_right.data(),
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
        "Block independence at all supported hold lengths");
}

void TestResetAndParameterChanges()
{
    CrushEngine engine;

    engine.SetBitDepth(4);
    engine.SetHoldLength(MAX_HOLD);

    float left = 0.0f;
    float right = 0.0f;

    engine.ProcessFrame(
        0.5f, -0.5f, left, right);

    engine.ProcessFrame(
        0.25f, -0.25f, left, right);

    Check(
        left == 0.5f && right == -0.5f,
        "Held frame persists");

    engine.Reset();

    engine.ProcessFrame(
        0.25f, -0.25f, left, right);

    Check(
        left == 0.25f && right == -0.25f,
        "Reset forces fresh capture");

    Check(
        engine.GetBitDepth() == 4
        && engine.GetHoldLength() == MAX_HOLD,
        "Reset preserves parameter settings");

    engine.SetHoldLength(MAX_HOLD);

    engine.ProcessFrame(
        0.5f, -0.5f, left, right);

    Check(
        left == 0.25f && right == -0.25f,
        "Unchanged hold parameter preserves state");

    engine.SetHoldLength(8);

    engine.ProcessFrame(
        0.5f, -0.5f, left, right);

    Check(
        left == 0.5f && right == -0.5f,
        "Hold length change forces fresh capture");

    engine.SetBitDepth(4);

    engine.ProcessFrame(
        0.25f, -0.25f, left, right);

    Check(
        left == 0.5f && right == -0.5f,
        "Unchanged bit depth preserves state");

    engine.SetBitDepth(2);

    engine.ProcessFrame(
        0.1f, -0.1f, left, right);

    Check(
        left == 0.0f && right == 0.0f,
        "Bit depth change forces fresh capture");

    engine.Init(48000.0f);

    engine.ProcessFrame(
        0.125f, -0.125f, left, right);

    Check(
        left == 0.125f && right == -0.125f,
        "Initialization clears processing state");
}

void TestZeroLengthBlock()
{
    CrushEngine engine;

    engine.SetBitDepth(4);
    engine.SetHoldLength(2);

    float left = 0.0f;
    float right = 0.0f;

    engine.ProcessFrame(
        0.5f, -0.5f, left, right);

    engine.ProcessBlock(
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        0);

    engine.ProcessFrame(
        0.25f, -0.25f, left, right);

    Check(
        left == 0.5f && right == -0.5f,
        "Zero-length block preserves hold state");

    engine.ProcessFrame(
        0.25f, -0.25f, left, right);

    Check(
        left == 0.25f && right == -0.25f,
        "Capture resumes at expected frame");
}

} // namespace

int main()
{
    std::cout
        << "CORRUPT_01 // CRUSH SAMPLE-AND-HOLD TEST\n"
        << "========================================\n\n";

    TestParameters();
    TestStereoHold();
    TestAllHoldLengths();
    TestBlockIndependence();
    TestResetAndParameterChanges();
    TestZeroLengthBlock();

    std::cout
        << "\n========================================\n"
        << "Passed: " << passed << '\n'
        << "Failed: " << failed << '\n'
        << "Total:  " << passed + failed << '\n';

    if(failed != 0)
    {
        return EXIT_FAILURE;
    }

    std::cout
        << "\nAll sample-and-hold tests passed.\n";

    return EXIT_SUCCESS;
}
