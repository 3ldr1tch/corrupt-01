/*
 * CORRUPT_01
 * CRUSH_001 Engine Verification
 *
 * Hardware revision: REV_00
 *
 * Tests:
 * - Initialization
 * - Parameter bounds
 * - Signed amplitude quantization
 * - Rounding behavior
 * - Input saturation
 * - Nonfinite input handling
 * - Quantization level enumeration
 * - Monotonicity
 */

#include "engines/CrushEngine.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <set>

namespace
{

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
    corrupt::CrushEngine engine;

    Check(
        engine.GetBitDepth() == 16,
        "Default bit depth");

    engine.Init(44100.0f);

    Check(
        engine.GetSampleRate() == 44100.0f,
        "Sample rate initialization");

    engine.SetBitDepth(4);
    engine.Init(48000.0f);

    Check(
        engine.GetBitDepth() == 16,
        "Initialization restores default bit depth");

    engine.Init(0.0f);

    Check(
        engine.GetSampleRate() == 48000.0f,
        "Invalid sample rate fallback");

    engine.Init(
        std::numeric_limits<float>::quiet_NaN());

    Check(
        engine.GetSampleRate() == 48000.0f,
        "Nonfinite sample rate fallback");
}

void TestParameterBounds()
{
    corrupt::CrushEngine engine;

    engine.SetBitDepth(8);

    Check(
        engine.GetBitDepth() == 8,
        "Valid bit depth selection");

    engine.SetBitDepth(-10);

    Check(
        engine.GetBitDepth() == 2,
        "Minimum bit depth clamp");

    engine.SetBitDepth(100);

    Check(
        engine.GetBitDepth() == 16,
        "Maximum bit depth clamp");
}

void TestTwoBitQuantization()
{
    corrupt::CrushEngine engine;
    engine.SetBitDepth(2);

    Check(
        engine.Quantize(-1.0f) == -1.0f,
        "2-bit negative full scale");

    Check(
        engine.Quantize(-0.8f) == -1.0f,
        "2-bit negative saturation region");

    Check(
        engine.Quantize(-0.3f) == -0.5f,
        "2-bit negative quantization");

    Check(
        engine.Quantize(-0.1f) == 0.0f,
        "2-bit negative dead zone");

    Check(
        engine.Quantize(0.0f) == 0.0f,
        "2-bit silence preservation");

    Check(
        engine.Quantize(0.1f) == 0.0f,
        "2-bit positive dead zone");

    Check(
        engine.Quantize(0.3f) == 0.5f,
        "2-bit positive quantization");

    Check(
        engine.Quantize(1.0f) == 0.5f,
        "2-bit positive full-scale limit");
}

void TestRounding()
{
    corrupt::CrushEngine engine;
    engine.SetBitDepth(2);

    Check(
        engine.Quantize(0.25f) == 0.5f,
        "Positive halfway rounds away from zero");

    Check(
        engine.Quantize(-0.25f) == -0.5f,
        "Negative halfway rounds away from zero");

    Check(
        engine.Quantize(-0.75f) == -1.0f,
        "Negative upper halfway boundary");

    engine.SetBitDepth(4);

    Check(
        engine.Quantize(0.0625f) == 0.125f,
        "4-bit positive halfway rounding");

    Check(
        engine.Quantize(-0.0625f) == -0.125f,
        "4-bit negative halfway rounding");
}

void TestInputSaturation()
{
    corrupt::CrushEngine engine;
    engine.SetBitDepth(8);

    Check(
        engine.Quantize(-10.0f) == -1.0f,
        "Negative out-of-range input clamp");

    Check(
        engine.Quantize(10.0f) == 127.0f / 128.0f,
        "Positive out-of-range input clamp");

    Check(
        engine.Quantize(
            std::numeric_limits<float>::max())
            == 127.0f / 128.0f,
        "Maximum finite float input");
}

void TestNonfiniteInput()
{
    corrupt::CrushEngine engine;

    Check(
        engine.Quantize(
            std::numeric_limits<float>::quiet_NaN())
            == 0.0f,
        "NaN input converted to silence");

    Check(
        engine.Quantize(
            std::numeric_limits<float>::infinity())
            == 0.0f,
        "Positive infinity converted to silence");

    Check(
        engine.Quantize(
            -std::numeric_limits<float>::infinity())
            == 0.0f,
        "Negative infinity converted to silence");
}

void TestQuantizationLevels()
{
    corrupt::CrushEngine engine;

    for(int bits = 2; bits <= 16; ++bits)
    {
        engine.SetBitDepth(bits);

        const int scale = 1 << (bits - 1);

        std::set<float> levels;

        bool exact_codes = true;

        for(int code = -scale; code < scale; ++code)
        {
            const float input =
                static_cast<float>(code)
                / static_cast<float>(scale);

            const float output =
                engine.Quantize(input);

            levels.insert(output);

            if(output != input)
            {
                exact_codes = false;
            }
        }

        const bool valid =
            levels.size()
                == static_cast<std::size_t>(2 * scale)
            && exact_codes;

        if(valid)
        {
            ++passed;

            std::cout
                << "[PASS] "
                << bits
                << "-bit quantization: "
                << levels.size()
                << " distinct exact levels\n";
        }
        else
        {
            ++failed;

            std::cerr
                << "[FAIL] "
                << bits
                << "-bit quantization levels\n";
        }
    }
}

void TestMonotonicity()
{
    corrupt::CrushEngine engine;

    bool monotonic = true;
    bool bounded = true;

    for(int bits = 2; bits <= 16; ++bits)
    {
        engine.SetBitDepth(bits);

        const float scale =
            static_cast<float>(1u << (bits - 1));

        const float maximum =
            (scale - 1.0f) / scale;

        float previous = engine.Quantize(-1.0f);

        for(int i = 1; i <= 65536; ++i)
        {
            const float input =
                -1.0f
                + 2.0f * static_cast<float>(i)
                    / 65536.0f;

            const float output =
                engine.Quantize(input);

            if(output < previous)
            {
                monotonic = false;
            }

            if(!std::isfinite(output)
                || output < -1.0f
                || output > maximum)
            {
                bounded = false;
            }

            previous = output;
        }
    }

    Check(
        monotonic,
        "Monotonic transfer function at all bit depths");

    Check(
        bounded,
        "Finite bounded output at all bit depths");
}

} // namespace

int main()
{
    std::cout
        << "CORRUPT_01 // CRUSH_001 ENGINE TEST\n"
        << "===================================\n\n";

    TestInitialization();
    TestParameterBounds();
    TestTwoBitQuantization();
    TestRounding();
    TestInputSaturation();
    TestNonfiniteInput();
    TestQuantizationLevels();
    TestMonotonicity();

    std::cout
        << "\n===================================\n"
        << "Passed: " << passed << '\n'
        << "Failed: " << failed << '\n'
        << "Total:  " << passed + failed << '\n';

    if(failed != 0)
    {
        std::cerr << "\nCRUSH engine tests FAILED.\n";

        return EXIT_FAILURE;
    }

    std::cout << "\nAll CRUSH engine tests passed.\n";

    return EXIT_SUCCESS;
}
