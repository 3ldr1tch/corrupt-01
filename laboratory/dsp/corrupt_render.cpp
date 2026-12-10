/*
 * CORRUPT_01
 * Desktop DSP Engineering Laboratory
 *
 * Native offline audio renderer.
 * Hardware revision: REV_00
 */

#include "SignalProcessor.h"

#include <sndfile.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <memory>

namespace
{

constexpr int SAMPLE_RATE = 48000;
constexpr int CHANNELS = 2;
constexpr std::size_t BLOCK_SIZE = 48;

using AudioFile = std::unique_ptr<SNDFILE, decltype(&sf_close)>;

double PeakToDbfs(float peak)
{
    if(peak <= 0.0f)
    {
        return -INFINITY;
    }

    return 20.0 * std::log10(static_cast<double>(peak));
}

void PrintUsage(const char* program)
{
    std::cout
        << "CORRUPT_01 // NATIVE AUDIO RENDERER\n\n"
        << "Usage:\n"
        << "  " << program << " <input.wav> <output.wav>\n\n"
        << "Input requirements:\n"
        << "  Stereo WAV\n"
        << "  48000 Hz sample rate\n\n"
        << "Output format:\n"
        << "  Stereo 32-bit floating-point WAV\n";
}

} // namespace

int main(int argc, char* argv[])
{
    if(argc != 3)
    {
        PrintUsage(argv[0]);
        return EXIT_FAILURE;
    }

    const std::filesystem::path input_path = argv[1];
    const std::filesystem::path output_path = argv[2];

    if(!std::filesystem::is_regular_file(input_path))
    {
        std::cerr << "[ERROR] Input file does not exist.\n";
        return EXIT_FAILURE;
    }

    if(std::filesystem::exists(output_path)
        || std::filesystem::is_symlink(output_path))
    {
        std::cerr << "[ERROR] Output file already exists.\n";
        return EXIT_FAILURE;
    }

    SF_INFO input_info{};

    AudioFile input(
        sf_open(input_path.c_str(), SFM_READ, &input_info),
        &sf_close
    );

    if(!input)
    {
        std::cerr
            << "[ERROR] Cannot open input: "
            << sf_strerror(nullptr) << '\n';

        return EXIT_FAILURE;
    }

    if((input_info.format & SF_FORMAT_TYPEMASK) != SF_FORMAT_WAV)
    {
        std::cerr << "[ERROR] Input must be a WAV file.\n";
        return EXIT_FAILURE;
    }

    if(input_info.channels != CHANNELS)
    {
        std::cerr << "[ERROR] Input must be stereo.\n";
        return EXIT_FAILURE;
    }

    if(input_info.samplerate != SAMPLE_RATE)
    {
        std::cerr << "[ERROR] Input must be 48000 Hz.\n";
        return EXIT_FAILURE;
    }

    if(input_info.frames <= 0)
    {
        std::cerr << "[ERROR] Input contains no audio.\n";
        return EXIT_FAILURE;
    }

    SF_INFO output_info{};

    output_info.samplerate = SAMPLE_RATE;
    output_info.channels = CHANNELS;
    output_info.format = SF_FORMAT_WAV | SF_FORMAT_FLOAT;

    if(!sf_format_check(&output_info))
    {
        std::cerr << "[ERROR] Invalid output format.\n";
        return EXIT_FAILURE;
    }

    AudioFile output(
        sf_open(output_path.c_str(), SFM_WRITE, &output_info),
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

    std::array<float, BLOCK_SIZE * CHANNELS> input_buffer{};
    std::array<float, BLOCK_SIZE * CHANNELS> output_buffer{};

    std::array<float, BLOCK_SIZE> input_left{};
    std::array<float, BLOCK_SIZE> input_right{};
    std::array<float, BLOCK_SIZE> output_left{};
    std::array<float, BLOCK_SIZE> output_right{};

    sf_count_t total_frames = 0;

    float input_peak = 0.0f;
    float output_peak = 0.0f;

    std::cout << "CORRUPT_01 // NATIVE AUDIO RENDERER\n\n";

    std::cout
        << "Input:       " << input_path << '\n'
        << "Output:      " << output_path << '\n'
        << "Sample rate: " << SAMPLE_RATE << " Hz\n"
        << "Channels:    " << CHANNELS << '\n'
        << "Block size:  " << BLOCK_SIZE << " frames\n"
        << "Engine:      PASSTHROUGH\n\n";

    const auto start_time = std::chrono::steady_clock::now();

    while(true)
    {
        const sf_count_t frames_read = sf_readf_float(
            input.get(),
            input_buffer.data(),
            BLOCK_SIZE
        );

        if(frames_read <= 0)
        {
            break;
        }

        const auto frames = static_cast<std::size_t>(frames_read);

        for(std::size_t i = 0; i < frames; ++i)
        {
            input_left[i] = input_buffer[i * CHANNELS];
            input_right[i] = input_buffer[i * CHANNELS + 1];

            if(!std::isfinite(input_left[i])
                || !std::isfinite(input_right[i]))
            {
                std::cerr << "[ERROR] Non-finite input sample.\n";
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
                std::cerr << "[ERROR] Non-finite DSP output.\n";
                return EXIT_FAILURE;
            }

            output_buffer[i * CHANNELS] = output_left[i];
            output_buffer[i * CHANNELS + 1] = output_right[i];

            output_peak = std::max({
                output_peak,
                std::abs(output_left[i]),
                std::abs(output_right[i])
            });
        }

        const sf_count_t frames_written = sf_writef_float(
            output.get(),
            output_buffer.data(),
            frames_read
        );

        if(frames_written != frames_read)
        {
            std::cerr << "[ERROR] Incomplete audio write.\n";
            return EXIT_FAILURE;
        }

        total_frames += frames_written;
    }

    if(sf_error(input.get()) != SF_ERR_NO_ERROR
        || total_frames != input_info.frames)
    {
        std::cerr << "[ERROR] Incomplete audio read.\n";
        return EXIT_FAILURE;
    }

    sf_write_sync(output.get());

    if(sf_error(output.get()) != SF_ERR_NO_ERROR)
    {
        std::cerr << "[ERROR] Output synchronization failed.\n";
        return EXIT_FAILURE;
    }

    if(sf_close(output.release()) != 0)
    {
        std::cerr << "[ERROR] Output finalization failed.\n";
        return EXIT_FAILURE;
    }

    const auto end_time = std::chrono::steady_clock::now();

    const double elapsed =
        std::chrono::duration<double>(
            end_time - start_time
        ).count();

    const double audio_duration =
        static_cast<double>(total_frames) / SAMPLE_RATE;

    std::cout << std::fixed << std::setprecision(6);

    std::cout
        << "Frames processed: " << total_frames << '\n'
        << "Audio duration:   " << audio_duration << " s\n"
        << "Processing time:  " << elapsed << " s\n";

    if(elapsed > 0.0)
    {
        std::cout
            << "Realtime factor:  "
            << audio_duration / elapsed << "x\n";
    }

    std::cout << std::setprecision(2);

    std::cout
        << "Input peak:       " << PeakToDbfs(input_peak)
        << " dBFS\n"
        << "Output peak:      " << PeakToDbfs(output_peak)
        << " dBFS\n\n"
        << "[OK] Rendering complete.\n";

    return EXIT_SUCCESS;
}
