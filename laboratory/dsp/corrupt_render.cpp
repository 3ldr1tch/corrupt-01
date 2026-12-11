/*
 * CORRUPT_01
 * Desktop DSP Engineering Laboratory
 *
 * Native offline audio renderer.
 * Hardware revision: REV_00
 *
 * Supports transparent passthrough and CRUSH_001.
 */

#include "SignalProcessor.h"

#include <sndfile.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace
{

constexpr int SAMPLE_RATE = 48000;
constexpr int CHANNELS = 2;
constexpr std::size_t BLOCK_SIZE = 48;

constexpr int MIN_HOLD =
    corrupt::CrushEngine::MIN_HOLD_LENGTH;

constexpr int MAX_HOLD =
    corrupt::CrushEngine::MAX_HOLD_LENGTH;

using AudioFile =
    std::unique_ptr<SNDFILE, decltype(&sf_close)>;

struct RenderOptions
{
    corrupt::EngineType engine =
        corrupt::EngineType::None;

    int bits = 16;
    int hold = 1;

    float mix = 1.0f;

    bool bypass = false;

    std::filesystem::path input_path;
    std::filesystem::path output_path;
};

enum class ParseResult
{
    Success,
    Help,
    Error
};

double PeakToDbfs(float peak)
{
    if(peak <= 0.0f)
    {
        return -INFINITY;
    }

    return 20.0 * std::log10(
        static_cast<double>(peak));
}

const char* EngineName(corrupt::EngineType engine)
{
    switch(engine)
    {
        case corrupt::EngineType::Crush:
            return "CRUSH_001";

        case corrupt::EngineType::None:
        default:
            return "PASSTHROUGH";
    }
}

void PrintUsage(const char* program)
{
    std::cout
        << "CORRUPT_01 // NATIVE AUDIO RENDERER\n\n"

        << "Usage:\n"
        << "  " << program
        << " [options] <input.wav> <output.wav>\n\n"

        << "Options:\n"
        << "  --engine <none|crush>  "
        << "Processing engine (default: none)\n"

        << "  --bits <2-16>         "
        << "CRUSH bit depth (default: 16)\n"

        << "  --hold <"
        << MIN_HOLD << "-" << MAX_HOLD << ">        "
        << "Sample hold length (default: 1)\n"

        << "  --mix <0.0-1.0>       "
        << "Wet signal mix (default: 1.0)\n"

        << "  --bypass              "
        << "Enable transparent bypass\n"

        << "  --help                "
        << "Display this help message\n\n"

        << "Input requirements:\n"
        << "  Stereo WAV\n"
        << "  48000 Hz sample rate\n\n"

        << "Output format:\n"
        << "  Stereo 32-bit floating-point WAV\n\n"

        << "Examples:\n"
        << "  " << program
        << " input.wav output.wav\n"

        << "  " << program
        << " --engine crush --bits 4"
        << " --hold 24 --mix 1.0"
        << " input.wav output.wav\n";
}

bool ParseInteger(
    std::string_view text,
    int minimum,
    int maximum,
    int& result)
{
    int value = 0;

    const auto parsed = std::from_chars(
        text.data(),
        text.data() + text.size(),
        value);

    if(parsed.ec != std::errc{}
        || parsed.ptr != text.data() + text.size()
        || value < minimum
        || value > maximum)
    {
        return false;
    }

    result = value;

    return true;
}

bool ParseMix(
    std::string_view text,
    float& result)
{
    float value = 0.0f;

    const auto parsed = std::from_chars(
        text.data(),
        text.data() + text.size(),
        value);

    if(parsed.ec != std::errc{}
        || parsed.ptr != text.data() + text.size()
        || !std::isfinite(value)
        || value < 0.0f
        || value > 1.0f)
    {
        return false;
    }

    result = value;

    return true;
}

ParseResult ParseArguments(
    int argc,
    char* argv[],
    RenderOptions& options)
{
    std::vector<std::string> positional;

    bool positional_only = false;

    for(int i = 1; i < argc; ++i)
    {
        const std::string_view argument = argv[i];

        if(!positional_only && argument == "--")
        {
            positional_only = true;
            continue;
        }

        if(positional_only)
        {
            positional.emplace_back(argument);
            continue;
        }

        if(argument == "--help" || argument == "-h")
        {
            return ParseResult::Help;
        }

        if(argument == "--bypass")
        {
            options.bypass = true;
            continue;
        }

        if(argument == "--engine"
            || argument == "--bits"
            || argument == "--hold"
            || argument == "--mix")
        {
            if(i + 1 >= argc)
            {
                std::cerr
                    << "[ERROR] Missing value for "
                    << argument << '\n';

                return ParseResult::Error;
            }

            const std::string_view value = argv[++i];

            if(argument == "--engine")
            {
                if(value == "none")
                {
                    options.engine =
                        corrupt::EngineType::None;
                }
                else if(value == "crush")
                {
                    options.engine =
                        corrupt::EngineType::Crush;
                }
                else
                {
                    std::cerr
                        << "[ERROR] Invalid engine: "
                        << value << '\n';

                    return ParseResult::Error;
                }
            }
            else if(argument == "--bits")
            {
                if(!ParseInteger(
                    value, 2, 16, options.bits))
                {
                    std::cerr
                        << "[ERROR] Bit depth must "
                        << "be an integer from 2 to 16.\n";

                    return ParseResult::Error;
                }
            }
                        else if(argument == "--hold")
            {
                if(!ParseInteger(
                    value,
                    MIN_HOLD,
                    MAX_HOLD,
                    options.hold))
                {
                    std::cerr
                        << "[ERROR] Hold length must "
                        << "be an integer from "
                        << MIN_HOLD << " to "
                        << MAX_HOLD << ".\n";

                    return ParseResult::Error;
                }
            }
            else if(argument == "--mix")
            {
                if(!ParseMix(value, options.mix))
                {
                    std::cerr
                        << "[ERROR] Mix must be "
                        << "a finite value from 0.0 to 1.0.\n";

                    return ParseResult::Error;
                }
            }

            continue;
        }

        if(!argument.empty()
            && argument.front() == '-')
        {
            std::cerr
                << "[ERROR] Unknown option: "
                << argument << '\n';

            return ParseResult::Error;
        }

        positional.emplace_back(argument);
    }

    if(positional.size() != 2)
    {
        std::cerr
            << "[ERROR] Expected input and output paths.\n";

        return ParseResult::Error;
    }

    options.input_path = positional[0];
    options.output_path = positional[1];

    return ParseResult::Success;
}

void PrintConfiguration(
    const RenderOptions& options)
{
    std::cout
        << "CORRUPT_01 // NATIVE AUDIO RENDERER\n\n"

        << "Input:          "
        << options.input_path << '\n'

        << "Output:         "
        << options.output_path << '\n'

        << "Sample rate:    "
        << SAMPLE_RATE << " Hz\n"

        << "Channels:       "
        << CHANNELS << '\n'

        << "Block size:     "
        << BLOCK_SIZE << " frames\n"

        << "Engine:         "
        << EngineName(options.engine) << '\n'

        << "Bypass:         "
        << (options.bypass ? "ON" : "OFF") << '\n';

    if(options.engine == corrupt::EngineType::Crush)
    {
        const double effective_rate =
            static_cast<double>(SAMPLE_RATE)
            / options.hold;

        std::cout
            << "Bit depth:      "
            << options.bits << " bits\n"

            << "Hold length:    "
            << options.hold << " frames\n"

            << std::fixed << std::setprecision(2)

            << "Effective rate: "
            << effective_rate << " Hz\n"

            << "Wet mix:        "
            << options.mix * 100.0f << "%\n";
    }

    std::cout << '\n';
}

} // namespace

int main(int argc, char* argv[])
{
    RenderOptions options;

    const ParseResult parse_result =
        ParseArguments(argc, argv, options);

    if(parse_result == ParseResult::Help)
    {
        PrintUsage(argv[0]);
        return EXIT_SUCCESS;
    }

    if(parse_result == ParseResult::Error)
    {
        PrintUsage(argv[0]);
        return EXIT_FAILURE;
    }

    const auto& input_path = options.input_path;
    const auto& output_path = options.output_path;

    if(!std::filesystem::is_regular_file(input_path))
    {
        std::cerr
            << "[ERROR] Input file does not exist.\n";

        return EXIT_FAILURE;
    }

    if(std::filesystem::exists(output_path)
        || std::filesystem::is_symlink(output_path))
    {
        std::cerr
            << "[ERROR] Output file already exists.\n";

        return EXIT_FAILURE;
    }

    SF_INFO input_info{};

    AudioFile input(
        sf_open(
            input_path.c_str(),
            SFM_READ,
            &input_info),
        &sf_close
    );

    if(!input)
    {
        std::cerr
            << "[ERROR] Cannot open input: "
            << sf_strerror(nullptr) << '\n';

        return EXIT_FAILURE;
    }

    if((input_info.format & SF_FORMAT_TYPEMASK)
        != SF_FORMAT_WAV)
    {
        std::cerr
            << "[ERROR] Input must be a WAV file.\n";

        return EXIT_FAILURE;
    }

    if(input_info.channels != CHANNELS)
    {
        std::cerr
            << "[ERROR] Input must be stereo.\n";

        return EXIT_FAILURE;
    }

    if(input_info.samplerate != SAMPLE_RATE)
    {
        std::cerr
            << "[ERROR] Input must be 48000 Hz.\n";

        return EXIT_FAILURE;
    }

    if(input_info.frames <= 0)
    {
        std::cerr
            << "[ERROR] Input contains no audio.\n";

        return EXIT_FAILURE;
    }

    SF_INFO output_info{};

    output_info.samplerate = SAMPLE_RATE;
    output_info.channels = CHANNELS;

    output_info.format =
        SF_FORMAT_WAV | SF_FORMAT_FLOAT;

    if(!sf_format_check(&output_info))
    {
        std::cerr
            << "[ERROR] Invalid output format.\n";

        return EXIT_FAILURE;
    }

    AudioFile output(
        sf_open(
            output_path.c_str(),
            SFM_WRITE,
            &output_info),
        &sf_close
    );

    if(!output)
    {
        std::cerr
            << "[ERROR] Cannot open output: "
            << sf_strerror(nullptr) << '\n';

        return EXIT_FAILURE;
    }

    corrupt::SignalProcessor processor;

    processor.Init(static_cast<float>(SAMPLE_RATE));

    processor.SetEngine(options.engine);
    processor.SetCrushBitDepth(options.bits);
    processor.SetCrushHoldLength(options.hold);
    processor.SetMix(options.mix);
    processor.SetBypass(options.bypass);

    std::array<float, BLOCK_SIZE * CHANNELS>
        input_buffer{};

    std::array<float, BLOCK_SIZE * CHANNELS>
        output_buffer{};

    std::array<float, BLOCK_SIZE> input_left{};
    std::array<float, BLOCK_SIZE> input_right{};
    std::array<float, BLOCK_SIZE> output_left{};
    std::array<float, BLOCK_SIZE> output_right{};

    sf_count_t total_frames = 0;

    float input_peak = 0.0f;
    float output_peak = 0.0f;

    PrintConfiguration(options);

    const auto start_time =
        std::chrono::steady_clock::now();

    while(true)
    {
        const sf_count_t frames_read =
            sf_readf_float(
                input.get(),
                input_buffer.data(),
                BLOCK_SIZE
            );

        if(frames_read <= 0)
        {
            break;
        }

        const auto frames =
            static_cast<std::size_t>(frames_read);

        for(std::size_t i = 0; i < frames; ++i)
        {
            input_left[i] =
                input_buffer[i * CHANNELS];

            input_right[i] =
                input_buffer[i * CHANNELS + 1];

            if(!std::isfinite(input_left[i])
                || !std::isfinite(input_right[i]))
            {
                std::cerr
                    << "[ERROR] Non-finite input sample.\n";

                return EXIT_FAILURE;
            }

            input_peak = std::max({
                input_peak,
                std::abs(input_left[i]),
                std::abs(input_right[i])
            });
        }

        processor.ProcessBlock(
            input_left.data(),
            input_right.data(),
            output_left.data(),
            output_right.data(),
            frames
        );

        for(std::size_t i = 0; i < frames; ++i)
        {
            if(!std::isfinite(output_left[i])
                || !std::isfinite(output_right[i]))
            {
                std::cerr
                    << "[ERROR] Non-finite DSP output.\n";

                return EXIT_FAILURE;
            }

            output_buffer[i * CHANNELS] =
                output_left[i];

            output_buffer[i * CHANNELS + 1] =
                output_right[i];

            output_peak = std::max({
                output_peak,
                std::abs(output_left[i]),
                std::abs(output_right[i])
            });
        }

        const sf_count_t frames_written =
            sf_writef_float(
                output.get(),
                output_buffer.data(),
                frames_read
            );

        if(frames_written != frames_read)
        {
            std::cerr
                << "[ERROR] Incomplete audio write.\n";

            return EXIT_FAILURE;
        }

        total_frames += frames_written;
    }

    if(sf_error(input.get()) != SF_ERR_NO_ERROR
        || total_frames != input_info.frames)
    {
        std::cerr
            << "[ERROR] Incomplete audio read.\n";

        return EXIT_FAILURE;
    }

    sf_write_sync(output.get());

    if(sf_error(output.get()) != SF_ERR_NO_ERROR)
    {
        std::cerr
            << "[ERROR] Output synchronization failed.\n";

        return EXIT_FAILURE;
    }

    if(sf_close(output.release()) != 0)
    {
        std::cerr
            << "[ERROR] Output finalization failed.\n";

        return EXIT_FAILURE;
    }

    const auto end_time =
        std::chrono::steady_clock::now();

    const double elapsed =
        std::chrono::duration<double>(
            end_time - start_time
        ).count();

    const double audio_duration =
        static_cast<double>(total_frames)
        / SAMPLE_RATE;

    std::cout << std::fixed << std::setprecision(6);

    std::cout
        << "Frames processed: " << total_frames << '\n'

        << "Audio duration:   "
        << audio_duration << " s\n"

        << "Processing time:  "
        << elapsed << " s\n";

    if(elapsed > 0.0)
    {
        std::cout
            << "Realtime factor:  "
            << audio_duration / elapsed << "x\n";
    }

    std::cout << std::setprecision(2);

    std::cout
        << "Input peak:       "
        << PeakToDbfs(input_peak) << " dBFS\n"

        << "Output peak:      "
        << PeakToDbfs(output_peak) << " dBFS\n\n"

        << "[OK] Rendering complete.\n";

    return EXIT_SUCCESS;
}
