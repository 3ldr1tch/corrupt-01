/*
 * CORRUPT_01
 * Portable DSP Core Verification
 *
 * Test: Stereo signal passthrough
 */

#include "SignalProcessor.h"

#include <array>
#include <iostream>
#include <cstdlib>

int main()
{
    constexpr std::size_t frames = 8;
    constexpr float sample_rate = 48000.0f;

    corrupt::SignalProcessor processor;
    processor.Init(sample_rate);

    const std::array<float, frames> input_left = {
        0.0f, 0.25f, 0.5f, 1.0f,
        -0.25f, -0.5f, -1.0f, 0.0f
    };

    const std::array<float, frames> input_right = {
        1.0f, 0.5f, 0.25f, 0.0f,
        -1.0f, -0.5f, -0.25f, 0.0f
    };

    std::array<float, frames> output_left{};
    std::array<float, frames> output_right{};

    std::cout << "CORRUPT_01 // DSP CORE TEST\n\n";

    if(processor.GetSampleRate() != sample_rate)
    {
        std::cerr << "[FAIL] Sample rate initialization\n";
        return EXIT_FAILURE;
    }

    std::cout << "[PASS] Sample rate initialization\n";

    processor.ProcessBlock(
        input_left.data(),
        input_right.data(),
        output_left.data(),
        output_right.data(),
        frames);

    if(input_left != output_left)
    {
        std::cerr << "[FAIL] Left channel passthrough\n";
        return EXIT_FAILURE;
    }

    std::cout << "[PASS] Left channel passthrough\n";

    if(input_right != output_right)
    {
        std::cerr << "[FAIL] Right channel passthrough\n";
        return EXIT_FAILURE;
    }

    std::cout << "[PASS] Right channel passthrough\n";

    std::cout << "\nAll DSP tests passed.\n";

    return EXIT_SUCCESS;
}
