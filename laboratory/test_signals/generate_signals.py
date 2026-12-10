#!/usr/bin/env python3

"""
CORRUPT_01
Desktop DSP Engineering Laboratory

Deterministic reference audio signal generator.
Hardware revision: REV_00
"""

from pathlib import Path

import numpy as np
import soundfile as sf
from scipy import signal


SAMPLE_RATE = 48000
PEAK_DBFS = -6.0
PEAK_AMPLITUDE = 10.0 ** (PEAK_DBFS / 20.0)
RNG_SEED = 1337

OUTPUT_DIR = Path(__file__).resolve().parent / "generated"


def timebase(duration):
    """Generate a sample-aligned timebase."""
    frames = round(duration * SAMPLE_RATE)
    return np.arange(frames, dtype=np.float64) / SAMPLE_RATE


def stereo(left, right=None):
    """Construct a stereo audio array."""
    if right is None:
        right = left

    return np.column_stack((left, right))


def normalize(audio):
    """Normalize both channels using a shared peak."""
    peak = np.max(np.abs(audio))

    if peak == 0:
        return audio

    return audio * (PEAK_AMPLITUDE / peak)


def write_signal(filename, audio):
    """Write a stereo floating-point WAV file."""
    audio = normalize(audio).astype(np.float32)

    if not np.all(np.isfinite(audio)):
        raise ValueError(f"Non-finite samples: {filename}")

    path = OUTPUT_DIR / filename

    sf.write(
        path,
        audio,
        SAMPLE_RATE,
        format="WAV",
        subtype="FLOAT",
    )

    peak = np.max(np.abs(audio))
    peak_dbfs = 20.0 * np.log10(peak)
    duration = len(audio) / SAMPLE_RATE

    print(
        f"[OK] {filename:<32} "
        f"{duration:6.2f}s  "
        f"{peak_dbfs:6.2f} dBFS"
    )


def generate_sine():
    t = timebase(5.0)

    left = np.sin(2.0 * np.pi * 1000.0 * t)
    right = np.sin(2.0 * np.pi * 1500.0 * t)

    return stereo(left, right)


def generate_square():
    t = timebase(5.0)

    left = signal.square(2.0 * np.pi * 220.0 * t)
    right = signal.square(2.0 * np.pi * 330.0 * t)

    return stereo(left, right)


def generate_sweep():
    duration = 10.0
    t = timebase(duration)

    sweep = signal.chirp(
        t,
        f0=20.0,
        f1=20000.0,
        t1=duration,
        method="logarithmic",
    )

    return stereo(sweep)


def generate_impulses():
    frames = SAMPLE_RATE * 5

    left = np.zeros(frames)
    right = np.zeros(frames)

    left[::SAMPLE_RATE] = 1.0

    offset = SAMPLE_RATE // 2
    right[offset::SAMPLE_RATE] = 1.0

    return stereo(left, right)


def generate_noise():
    rng = np.random.default_rng(RNG_SEED)

    frames = SAMPLE_RATE * 5

    left = rng.uniform(-1.0, 1.0, frames)
    right = rng.uniform(-1.0, 1.0, frames)

    return stereo(left, right)


def synth_kick():
    t = timebase(0.25)

    frequency = 45.0 + 120.0 * np.exp(-t * 45.0)
    phase = 2.0 * np.pi * np.cumsum(frequency) / SAMPLE_RATE

    envelope = np.exp(-t * 18.0)

    return np.sin(phase) * envelope


def synth_snare(rng):
    t = timebase(0.18)

    noise = rng.uniform(-1.0, 1.0, len(t))
    tone = np.sin(2.0 * np.pi * 180.0 * t)

    noise_envelope = np.exp(-t * 30.0)
    tone_envelope = np.exp(-t * 45.0)

    return (
        0.8 * noise * noise_envelope
        + 0.2 * tone * tone_envelope
    )


def synth_hat(rng):
    t = timebase(0.06)

    noise = rng.uniform(-1.0, 1.0, len(t))

    highpass = signal.butter(
        2,
        6000.0,
        btype="highpass",
        fs=SAMPLE_RATE,
        output="sos",
    )

    filtered = signal.sosfilt(highpass, noise)

    return filtered * np.exp(-t * 80.0)


def add_hit(audio, hit, position, gain, pan=0.0):
    """Mix a percussion hit into the stereo buffer."""
    start = round(position * SAMPLE_RATE)
    end = min(start + len(hit), len(audio))

    if start >= len(audio):
        return

    samples = hit[:end - start] * gain

    angle = (pan + 1.0) * np.pi / 4.0

    audio[start:end, 0] += samples * np.cos(angle)
    audio[start:end, 1] += samples * np.sin(angle)


def generate_breakbeat():
    rng = np.random.default_rng(RNG_SEED)

    bpm = 170.0
    bars = 8

    beat_duration = 60.0 / bpm
    step_duration = beat_duration / 4.0
    bar_duration = beat_duration * 4.0

    frames = round(bars * bar_duration * SAMPLE_RATE)

    audio = np.zeros((frames, 2), dtype=np.float64)

    kick = synth_kick()

    for bar in range(bars):
        bar_start = bar * bar_duration

        # Sixteenth-note positions within each bar.
        kick_steps = [0, 6, 10]
        snare_steps = [4, 12]
        ghost_steps = [9, 15]

        # Add a variation every fourth bar.
        if bar % 4 == 3:
            kick_steps = [0, 3, 6, 10, 14]
            ghost_steps = [7, 9, 13, 15]

        for step in kick_steps:
            add_hit(
                audio,
                kick,
                bar_start + step * step_duration,
                gain=1.0,
            )

        for step in snare_steps:
            add_hit(
                audio,
                synth_snare(rng),
                bar_start + step * step_duration,
                gain=0.85,
            )

        for step in ghost_steps:
            add_hit(
                audio,
                synth_snare(rng),
                bar_start + step * step_duration,
                gain=0.22,
                pan=-0.1,
            )

        for step in range(16):
            gain = 0.24 if step % 2 == 0 else 0.12
            pan = -0.35 if step % 2 == 0 else 0.35

            add_hit(
                audio,
                synth_hat(rng),
                bar_start + step * step_duration,
                gain=gain,
                pan=pan,
            )

    return audio


def main():
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    print("CORRUPT_01 // REFERENCE SIGNAL GENERATOR")
    print()
    print(f"Sample rate: {SAMPLE_RATE} Hz")
    print(f"Peak target: {PEAK_DBFS} dBFS")
    print(f"Random seed: {RNG_SEED}")
    print(f"Output:      {OUTPUT_DIR}")
    print()

    write_signal("01_sine.wav", generate_sine())
    write_signal("02_square.wav", generate_square())
    write_signal("03_frequency_sweep.wav", generate_sweep())
    write_signal("04_impulse_train.wav", generate_impulses())
    write_signal("05_white_noise.wav", generate_noise())
    write_signal("06_breakbeat_170bpm.wav", generate_breakbeat())

    print()
    print("Reference signal generation complete.")


if __name__ == "__main__":
    main()
