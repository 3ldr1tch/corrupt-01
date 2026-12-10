#!/usr/bin/env python3

"""
CORRUPT_01
Desktop DSP Engineering Laboratory

Audio measurement and comparison utility.
Hardware revision: REV_00
"""

import argparse
import json
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
import numpy as np
import soundfile as sf
from scipy import signal


CHANNEL_NAMES = ("Left", "Right")
SPECTRUM_FLOOR = -160.0
FFT_SIZE = 8192


def dbfs(value):
    """Convert linear amplitude to decibels."""
    if value <= 0.0:
        return None

    return float(20.0 * np.log10(value))


def format_db(value):
    if value is None:
        return "-inf dB"

    return f"{value:.4f} dB"


def load_audio(path):
    """Load and validate a stereo audio file."""
    audio, sample_rate = sf.read(
        path,
        dtype="float64",
        always_2d=True,
    )

    if audio.shape[1] != 2:
        raise ValueError(f"Expected stereo audio: {path}")

    if len(audio) == 0:
        raise ValueError(f"Empty audio file: {path}")

    if not np.all(np.isfinite(audio)):
        raise ValueError(f"Non-finite audio samples: {path}")

    return audio, sample_rate


def spectrum(samples, sample_rate):
    """Calculate an averaged one-sided power spectrum."""
    segment_size = min(FFT_SIZE, len(samples))

    frequencies, power = signal.welch(
        samples,
        fs=sample_rate,
        window="hann",
        nperseg=segment_size,
        noverlap=segment_size // 2,
        detrend=False,
        scaling="spectrum",
    )

    floor_power = 10.0 ** (SPECTRUM_FLOOR / 10.0)

    magnitude = 10.0 * np.log10(
        np.maximum(power, floor_power)
    )

    return frequencies, magnitude


def dominant_frequency(samples, sample_rate):
    """Estimate the strongest non-DC FFT bin."""
    centered = samples - np.mean(samples)

    if len(centered) < 3:
        return None

    if not np.any(centered):
        return None

    windowed = centered * np.hanning(len(centered))

    magnitude = np.abs(np.fft.rfft(windowed))

    frequencies = np.fft.rfftfreq(
        len(centered),
        d=1.0 / sample_rate,
    )

    index = np.argmax(magnitude[1:]) + 1

    return float(frequencies[index])


def measure_channel(samples, sample_rate):
    peak = float(np.max(np.abs(samples)))
    rms = float(np.sqrt(np.mean(samples ** 2)))

    return {
        "peak": peak,
        "peak_dbfs": dbfs(peak),
        "rms": rms,
        "rms_dbfs": dbfs(rms),
        "crest_factor_db": (
            dbfs(peak / rms) if rms > 0.0 else None
        ),
        "dc_offset": float(np.mean(samples)),
        "dominant_frequency_hz": dominant_frequency(
            samples,
            sample_rate,
        ),
        "samples_at_or_above_full_scale": int(
            np.count_nonzero(np.abs(samples) >= 1.0)
        ),
    }


def measure_audio(audio, sample_rate):
    return {
        "sample_rate": sample_rate,
        "channels": audio.shape[1],
        "frames": len(audio),
        "duration_seconds": len(audio) / sample_rate,
        "channel_measurements": {
            name.lower(): measure_channel(
                audio[:, index],
                sample_rate,
            )
            for index, name in enumerate(CHANNEL_NAMES)
        },
    }


def compare_audio(reference, processed):
    difference = processed - reference

    max_error = float(np.max(np.abs(difference)))
    rms_error = float(
        np.sqrt(np.mean(difference ** 2))
    )

    reference_rms = float(
        np.sqrt(np.mean(reference ** 2))
    )

    snr = None

    if rms_error > 0.0 and reference_rms > 0.0:
        snr = dbfs(reference_rms / rms_error)

    return {
        "samples_compared": int(reference.size),
        "exact_sample_match": bool(
            np.array_equal(reference, processed)
        ),
        "maximum_absolute_error": max_error,
        "rms_error": rms_error,
        "residual_peak_dbfs": dbfs(max_error),
        "residual_rms_dbfs": dbfs(rms_error),
        "reference_to_residual_db": snr,
    }


def print_measurements(label, measurements):
    print(f"\n=== {label} ===")

    print(
        f"Sample rate: {measurements['sample_rate']} Hz"
    )
    print(f"Frames:      {measurements['frames']}")
    print(
        f"Duration:    "
        f"{measurements['duration_seconds']:.6f} s"
    )

    for name, values in (
        measurements["channel_measurements"].items()
    ):
        print(f"\n{name.upper()} CHANNEL")

        print(
            f"  Peak:          "
            f"{format_db(values['peak_dbfs'])}FS"
        )
        print(
            f"  RMS:           "
            f"{format_db(values['rms_dbfs'])}FS"
        )
        print(
            f"  Crest factor:  "
            f"{format_db(values['crest_factor_db'])}"
        )
        print(
            f"  DC offset:     "
            f"{values['dc_offset']:.8e}"
        )

        frequency = values["dominant_frequency_hz"]

        if frequency is not None:
            print(f"  Dominant freq: {frequency:.2f} Hz")
        else:
            print("  Dominant freq: N/A")

        print(
            f"  Full scale:    "
            f"{values['samples_at_or_above_full_scale']}"
        )


def print_comparison(comparison):
    print("\n=== SAMPLE COMPARISON ===")

    print(
        f"Samples compared: "
        f"{comparison['samples_compared']}"
    )
    print(
        f"Exact match:      "
        f"{comparison['exact_sample_match']}"
    )
    print(
        f"Maximum error:    "
        f"{comparison['maximum_absolute_error']:.8e}"
    )
    print(
        f"RMS error:        "
        f"{comparison['rms_error']:.8e}"
    )
    print(
        f"Residual RMS:     "
        f"{format_db(comparison['residual_rms_dbfs'])}FS"
    )

    ratio = comparison["reference_to_residual_db"]

    if comparison["exact_sample_match"]:
        print("Reference/residual: +inf (zero residual)")
    elif ratio is not None:
        print(f"Reference/residual: {ratio:.4f} dB")
    else:
        print("Reference/residual: N/A")


def create_plots(
    reference,
    processed,
    sample_rate,
    output_path,
    zoom_ms,
):
    plt.style.use("dark_background")

    figure, axes = plt.subplots(
        3,
        2,
        figsize=(14, 10),
        constrained_layout=True,
    )

    figure.patch.set_facecolor("#101010")

    figure.suptitle(
        "CORRUPT_01 // SIGNAL ANALYSIS",
        fontsize=18,
        fontweight="bold",
        color="#e6e6e6",
    )

    zoom_frames = min(
        len(reference),
        max(1, round(sample_rate * zoom_ms / 1000.0)),
    )

    time_ms = (
        np.arange(zoom_frames) / sample_rate * 1000.0
    )

    difference = processed - reference

    for channel, name in enumerate(CHANNEL_NAMES):
        waveform_axis = axes[0, channel]
        spectrum_axis = axes[1, channel]
        residual_axis = axes[2, channel]

        waveform_axis.plot(
            time_ms,
            reference[:zoom_frames, channel],
            color="#bfc5cc",
            linewidth=1.2,
            label="Reference",
        )

        waveform_axis.plot(
            time_ms,
            processed[:zoom_frames, channel],
            color="#d83245",
            linewidth=0.9,
            linestyle="--",
            label="Processed",
        )

        waveform_axis.set_title(f"{name} // Waveform")
        waveform_axis.set_xlabel("Time (ms)")
        waveform_axis.set_ylabel("Amplitude")
        waveform_axis.legend(loc="upper right")

        ref_freq, ref_mag = spectrum(
            reference[:, channel],
            sample_rate,
        )

        out_freq, out_mag = spectrum(
            processed[:, channel],
            sample_rate,
        )

        waveform_axis.grid(alpha=0.15)

        spectrum_axis.semilogx(
            ref_freq[1:],
            ref_mag[1:],
            color="#bfc5cc",
            linewidth=1.2,
            label="Reference",
        )

        spectrum_axis.semilogx(
            out_freq[1:],
            out_mag[1:],
            color="#d83245",
            linewidth=0.9,
            linestyle="--",
            label="Processed",
        )

        spectrum_axis.set_title(f"{name} // Spectrum")
        spectrum_axis.set_xlabel("Frequency (Hz)")
        spectrum_axis.set_ylabel("Power spectrum (dB)")
        spectrum_axis.set_xlim(
            20,
            min(20000, sample_rate / 2),
        )
        spectrum_axis.legend(loc="upper right")
        spectrum_axis.grid(alpha=0.15, which="both")

        residual_axis.plot(
            time_ms,
            difference[:zoom_frames, channel],
            color="#d83245",
            linewidth=0.9,
        )

        residual_axis.set_title(f"{name} // Residual")
        residual_axis.set_xlabel("Time (ms)")
        residual_axis.set_ylabel("Output - input")
        residual_axis.grid(alpha=0.15)

        if not np.any(difference[:, channel]):
            residual_axis.set_ylim(-0.01, 0.01)

            residual_axis.text(
                0.5,
                0.8,
                "ZERO RESIDUAL",
                transform=residual_axis.transAxes,
                horizontalalignment="center",
                color="#62b89a",
                fontweight="bold",
            )

    for axis in axes.flat:
        axis.set_facecolor("#181818")

    figure.savefig(
        output_path,
        dpi=150,
        facecolor=figure.get_facecolor(),
    )

    plt.close(figure)


def main():
    parser = argparse.ArgumentParser(
        description="CORRUPT_01 audio analysis utility"
    )

    parser.add_argument("reference", type=Path)
    parser.add_argument("processed", type=Path)

    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path("build/analysis"),
    )

    parser.add_argument(
        "--zoom-ms",
        type=float,
        default=20.0,
    )

    parser.add_argument(
        "--require-exact",
        action="store_true",
        help="Return failure unless samples match exactly",
    )

    args = parser.parse_args()

    if not np.isfinite(args.zoom_ms) or args.zoom_ms <= 0:
        parser.error("--zoom-ms must be finite and positive")

    reference, ref_rate = load_audio(args.reference)
    processed, out_rate = load_audio(args.processed)

    if ref_rate != out_rate:
        parser.error("Sample rates do not match")

    if reference.shape != processed.shape:
        parser.error("Audio dimensions do not match")

    if ref_rate != 48000:
        parser.error("Expected 48000 Hz audio")

    args.output_dir.mkdir(
        parents=True,
        exist_ok=True,
    )

    reference_measurements = measure_audio(
        reference,
        ref_rate,
    )

    processed_measurements = measure_audio(
        processed,
        out_rate,
    )

    comparison = compare_audio(
        reference,
        processed,
    )

    report = {
        "reference_file": str(args.reference),
        "processed_file": str(args.processed),
        "reference": reference_measurements,
        "processed": processed_measurements,
        "comparison": comparison,
    }

    prefix = args.processed.stem

    json_path = args.output_dir / f"{prefix}_analysis.json"
    plot_path = args.output_dir / f"{prefix}_analysis.png"

    print("CORRUPT_01 // AUDIO ANALYSIS")

    print_measurements(
        "REFERENCE",
        reference_measurements,
    )

    print_measurements(
        "PROCESSED",
        processed_measurements,
    )

    print_comparison(comparison)

    with json_path.open("w", encoding="utf-8") as handle:
        json.dump(
            report,
            handle,
            indent=4,
            allow_nan=False,
        )

        handle.write("\n")

    create_plots(
        reference,
        processed,
        ref_rate,
        plot_path,
        args.zoom_ms,
    )

    print("\n=== GENERATED REPORTS ===")
    print(f"JSON: {json_path}")
    print(f"Plot: {plot_path}")

    if (
        args.require_exact
        and not comparison["exact_sample_match"]
    ):
        print("\n[FAIL] Exact sample comparison failed.")
        return 1

    print("\n[OK] Analysis complete.")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
