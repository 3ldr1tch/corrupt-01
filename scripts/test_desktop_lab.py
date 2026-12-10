#!/usr/bin/env python3

"""
CORRUPT_01
Desktop DSP Engineering Laboratory

Automated end-to-end passthrough regression suite.
Hardware revision: REV_00
"""

import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]

PYTHON = sys.executable

NATIVE_BUILD = ROOT / "build" / "native"
RENDERER = NATIVE_BUILD / "corrupt-render"

GENERATOR = (
    ROOT / "laboratory" / "test_signals"
    / "generate_signals.py"
)

ANALYZER = (
    ROOT / "laboratory" / "analysis"
    / "analyze_audio.py"
)

SIGNAL_DIR = (
    ROOT / "laboratory" / "test_signals"
    / "generated"
)

REGRESSION_DIR = ROOT / "build" / "regression"
RENDER_DIR = REGRESSION_DIR / "renders"
REPORT_DIR = REGRESSION_DIR / "reports"
LOG_DIR = REGRESSION_DIR / "logs"

SIGNALS = (
    ("01_sine.wav", 240000, 5),
    ("02_square.wav", 240000, 20),
    ("03_frequency_sweep.wav", 480000, 100),
    ("04_impulse_train.wav", 240000, 20),
    ("05_white_noise.wav", 240000, 20),
    ("06_breakbeat_170bpm.wav", 542118, 250),
)


def sha256(path):
    digest = hashlib.sha256()

    with path.open("rb") as handle:
        for block in iter(
            lambda: handle.read(65536),
            b"",
        ):
            digest.update(block)

    return digest.hexdigest()


def run_command(command, log_path):
    result = subprocess.run(
        [str(argument) for argument in command],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        check=False,
    )

    log_path.write_text(
        result.stdout,
        encoding="utf-8",
    )

    if result.returncode != 0:
        raise RuntimeError(
            f"Command failed with exit code "
            f"{result.returncode}. "
            f"See {log_path}"
        )

    return result.stdout


def test_signal(filename, expected_frames, zoom_ms):
    source = SIGNAL_DIR / filename

    output = (
        RENDER_DIR
        / f"{source.stem}_passthrough.wav"
    )

    render_log = (
        LOG_DIR / f"{source.stem}_render.log"
    )

    analysis_log = (
        LOG_DIR / f"{source.stem}_analysis.log"
    )

    report_path = (
        REPORT_DIR
        / f"{output.stem}_analysis.json"
    )

    plot_path = (
        REPORT_DIR
        / f"{output.stem}_analysis.png"
    )

    # Remove only this test's previous generated artifacts.
    output.unlink(missing_ok=True)
    report_path.unlink(missing_ok=True)
    plot_path.unlink(missing_ok=True)

    start = time.perf_counter()

    run_command(
        [RENDERER, source, output],
        render_log,
    )

    run_command(
        [
            PYTHON,
            ANALYZER,
            source,
            output,
            "--output-dir",
            REPORT_DIR,
            "--zoom-ms",
            zoom_ms,
            "--require-exact",
        ],
        analysis_log,
    )

    with report_path.open(
        "r",
        encoding="utf-8",
    ) as handle:
        report = json.load(handle)

    reference = report["reference"]
    processed = report["processed"]
    comparison = report["comparison"]

    checks = {
        "reference_sample_rate": (
            reference["sample_rate"] == 48000
        ),
        "processed_sample_rate": (
            processed["sample_rate"] == 48000
        ),
        "reference_channels": (
            reference["channels"] == 2
        ),
        "processed_channels": (
            processed["channels"] == 2
        ),
        "reference_frames": (
            reference["frames"] == expected_frames
        ),
        "processed_frames": (
            processed["frames"] == expected_frames
        ),
        "sample_count": (
            comparison["samples_compared"]
            == expected_frames * 2
        ),
        "exact_sample_match": (
            comparison["exact_sample_match"] is True
        ),
        "maximum_error": (
            comparison["maximum_absolute_error"] == 0.0
        ),
        "rms_error": (
            comparison["rms_error"] == 0.0
        ),
        "plot_generated": (
            plot_path.is_file()
            and plot_path.stat().st_size > 0
        ),
    }

    passed = all(checks.values())

    elapsed = time.perf_counter() - start

    return {
        "signal": filename,
        "passed": passed,
        "frames": expected_frames,
        "samples_compared": (
            comparison["samples_compared"]
        ),
        "maximum_error": (
            comparison["maximum_absolute_error"]
        ),
        "rms_error": comparison["rms_error"],
        "reference_sha256": sha256(source),
        "processed_sha256": sha256(output),
        "elapsed_seconds": elapsed,
        "checks": checks,
        "report": str(report_path.relative_to(ROOT)),
    }


def main():
    print("CORRUPT_01 // DESKTOP REGRESSION SUITE")
    print()

    for directory in (
        RENDER_DIR,
        REPORT_DIR,
        LOG_DIR,
    ):
        directory.mkdir(
            parents=True,
            exist_ok=True,
        )

    if not RENDERER.is_file():
        print("[FAIL] Native renderer not found.")
        print("Build the native CMake targets first.")
        return 1

    start = time.perf_counter()

    try:
        run_command(
            [
                "ctest",
                "--test-dir",
                NATIVE_BUILD,
                "--output-on-failure",
                "--no-tests=error",
            ],
            LOG_DIR / "ctest.log",
        )

        print("[PASS] Native CTest suite")

        run_command(
            [PYTHON, GENERATOR],
            LOG_DIR / "generate_signals.log",
        )

        print("[PASS] Reference signal generation")

    except Exception as error:
        print(f"[FAIL] {error}")
        return 1

    print()
    print("=== AUDIO REGRESSION TESTS ===")

    results = []

    for filename, frames, zoom_ms in SIGNALS:
        try:
            result = test_signal(
                filename,
                frames,
                zoom_ms,
            )

        except Exception as error:
            result = {
                "signal": filename,
                "passed": False,
                "error": str(error),
            }

        results.append(result)

        if result["passed"]:
            print(
                f"[PASS] {filename:<32} "
                f"{result['samples_compared']:>10,} "
                f"samples"
            )
        else:
            print(f"[FAIL] {filename}")

            if "error" in result:
                print(f"       {result['error']}")

            for check, passed in (
                result.get("checks", {}).items()
            ):
                if not passed:
                    print(f"       Failed: {check}")

    passed_count = sum(
        result["passed"] for result in results
    )

    total_samples = sum(
        result.get("samples_compared", 0)
        for result in results
        if result["passed"]
    )

    elapsed = time.perf_counter() - start

    summary = {
        "suite": "CORRUPT_01 desktop passthrough",
        "hardware_revision": "REV_00",
        "passed": passed_count == len(SIGNALS),
        "tests_total": len(SIGNALS),
        "tests_passed": passed_count,
        "tests_failed": len(SIGNALS) - passed_count,
        "samples_verified": total_samples,
        "elapsed_seconds": elapsed,
        "results": results,
    }

    summary_path = (
        REGRESSION_DIR / "regression_summary.json"
    )

    with summary_path.open(
        "w",
        encoding="utf-8",
    ) as handle:
        json.dump(
            summary,
            handle,
            indent=4,
            allow_nan=False,
        )

        handle.write("\n")

    print()
    print("=== REGRESSION SUMMARY ===")
    print(f"Tests passed:     {passed_count}/{len(SIGNALS)}")
    print(f"Tests failed:     {len(SIGNALS) - passed_count}")
    print(f"Samples verified: {total_samples:,}")
    print(f"Elapsed time:     {elapsed:.3f} s")
    print(f"Summary:          {summary_path}")

    if not summary["passed"]:
        print("\n[FAIL] Desktop regression suite.")
        return 1

    print("\n[OK] All desktop regression tests passed.")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
