/*
 * CORRUPT_01
 * Programmable Signal Destruction Engine
 *
 * Hardware: REV_00
 * Firmware: 0.0.1-dev
 * Platform: Daisy Seed3
 *
 * Initial stereo audio passthrough firmware.
 */

#include "daisy_seed.h"
#include "SignalProcessor.h"

using namespace daisy;

namespace
{

DaisySeed hardware;
corrupt::SignalProcessor processor;

constexpr std::size_t AUDIO_BLOCK_SIZE = 48;
constexpr uint32_t HEARTBEAT_INTERVAL_MS = 500;

void AudioCallback(
    AudioHandle::InputBuffer in,
    AudioHandle::OutputBuffer out,
    std::size_t size)
{
    processor.ProcessBlock(
        in[0],
        in[1],
        out[0],
        out[1],
        size);
}

} // namespace

int main(void)
{
    // Initialize hardware and audio codec.
    hardware.Configure();
    hardware.Init();

    // Configure the audio processing pipeline.
    hardware.SetAudioSampleRate(
        SaiHandle::Config::SampleRate::SAI_48KHZ);

    hardware.SetAudioBlockSize(AUDIO_BLOCK_SIZE);

    // Initialize the portable DSP core.
    processor.Init(hardware.AudioSampleRate());

    // Start continuous stereo audio processing.
    hardware.StartAudio(AudioCallback);

    // Main control loop.
    bool led_state = false;

    while(true)
    {
        led_state = !led_state;

        hardware.SetLed(led_state);

        System::Delay(HEARTBEAT_INTERVAL_MS);
    }
}
