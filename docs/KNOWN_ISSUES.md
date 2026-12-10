# CORRUPT_01 Known Issues

Last updated: 2026-12-10

## Issue Register

| ID | Description | Status |
|----|-------------|--------|
| BUILD-001 | GCC 16 library compatibility | Resolved |
| BUILD-002 | DaisySP warnings treated as errors | Mitigated |
| BUILD-003 | FP interrupt register warning | Open |
| BUILD-004 | Non-C-compatible typedef warning | Open |
| BUILD-005 | Unimplemented newlib system calls | Review |
| BUILD-006 | ELF RWX load segment | Review |
| BUILD-007 | Nested dependency failure detection | Review |
| BUILD-008 | Firmware build reproducibility | Review |
| DBG-001 | GDB Python module incompatibility | Deferred |
| HW-001 | Physical hardware validation | Pending |
| ARCH-001 | Internal flash capacity | Review |
| TEST-001 | Limited DSP test coverage | Mitigated |
| TEST-002 | Regression build freshness | Review |
| LAB-001 | Audio measurement limitations | Review |
| LAB-002 | Desktop environment reproducibility | Review |
| LIC-001 | Project and dependency licensing | Pending |

## BUILD-001 - GCC 16 Compatibility

Library compilation, reference firmware linking
and original CORRUPT_01 firmware linking were
successful using ARM GCC 16.2.0.

Runtime compatibility has not yet been established.

## BUILD-002 - DaisySP Compilation

DaisySP drip.cpp contains unused variables that
trigger errors under the default compiler flags.

Verified workaround:

    make OPT="-O3 -Wno-error=unused-but-set-variable"

This preserves optimization and other warning
categories while making the affected warning
category nonfatal.

The workaround is incorporated into the automated
dependency build script.

No upstream source modifications were made.

## BUILD-003 - Floating-Point Interrupt Warning

Affected file:

    lib/libDaisy/core/startup_stm32h750xx.c

Observed diagnostic:

    FP registers might be clobbered despite
    'interrupt' attribute

Diagnostic occurs in both reference and original
firmware builds.

Investigate the affected interrupt handler and
floating-point context preservation before
real-time audio hardware validation.

## BUILD-004 - Typedef Compatibility

Affected file:

    lib/libDaisy/src/daisy_core.h

Compiler reports an anonymous non-C-compatible
type given a linkage name through a typedef.

Compilation succeeds. Review upstream fixes
before modifying source.

## BUILD-005 - Newlib System Calls

Reference and original firmware linking report
unimplemented system calls including:

- _close
- _fstat
- _isatty
- _lseek
- _read
- _write

Review when implementing functionality requiring
standard library I/O or filesystem access.

## BUILD-006 - RWX Load Segment

Reference and original firmware ELF files contain
a LOAD segment with read, write and execute
permissions.

Review linker script and target memory protection
requirements before production firmware release.

## BUILD-007 - Nested Dependency Failure Detection

The upstream DaisySP Makefile invokes the LGPL
dependency build followed by an informational
echo command.

This may mask a failed nested make invocation.

The automated dependency build script validates
the presence and readability of generated archives.

A clean dependency build was completed successfully.

However, incremental builds may retain an older
archive following a nested build failure.

Use clean dependency builds for baseline
verification until failure propagation is improved.

Review explicit nested dependency compilation
and artifact freshness validation.

## BUILD-008 - Firmware Build Reproducibility

The original firmware and subsequent clean
application rebuild produced different ELF
SHA-256 checksums.

Original ELF:

    e831d0f220da3439303232f048c3ade49b9c5d54285b3fe7bb4abbd76b8700d8

Subsequent ELF:

    e451f56faae2085ed01bd8dd3756145c872c0e79183fddea8fef1e804d524652

Application source and linker memory utilization
remained unchanged.

The cause of the checksum difference has not
been established.

Potential investigation areas:

- ELF metadata and debug information
- Compiler-generated build identifiers
- Embedded timestamps
- Dependency artifact differences
- Loadable section comparisons
- Raw firmware binary comparisons
- Build environment reproducibility

Identical memory utilization does not establish
identical executable contents.

Record BIN and ELF checksums in future
development baselines.

This issue does not block desktop DSP development.

## DBG-001 - GDB Python Compatibility

ARM GDB reports an ImportError involving
INTENSITY_BOLD in the _gdb Python module.

GDB starts with limited Python functionality.

Issue persists following a full system update.

Deferred until hardware debugging is required.

## HW-001 - Hardware Validation

Physical Daisy Seed3 hardware is not yet available
for testing.

Original CORRUPT_01 firmware compiles successfully.

Pending validation includes:

- Firmware flashing and execution
- Bootloader and recovery procedures
- Audio codec initialization
- Analog input and output voltage compatibility
- Stereo audio input and output
- Audio fidelity and noise floor
- End-to-end audio latency
- External SDRAM
- External QSPI flash
- ADC controls
- GPIO controls
- Floating-point interrupt behavior
- Real-time DSP performance

Do not interpret successful firmware compilation
as confirmation of hardware functionality.

Desktop regression results do not establish
embedded audio performance.

## ARCH-001 - Internal Flash Capacity

The reference Blink firmware occupies 52.43%
of the internal flash linker region.

CORRUPT_01 firmware 0.0.1-dev occupies:

- Used: 73860 bytes
- Capacity: 131072 bytes
- Remaining: 57212 bytes
- Utilization: 56.35%

External SDRAM and QSPI flash remain unused.

Desktop laboratory development did not increase
embedded firmware memory consumption.

Monitor internal flash consumption as additional
processing engines are implemented.

Evaluate external QSPI execution and bootloader
requirements as firmware complexity increases.

## TEST-001 - DSP Test Coverage

Initial native DSP tests pass successfully.

Verified behavior:

- Sample rate initialization check
- Left channel passthrough
- Right channel passthrough

The desktop laboratory additionally verifies:

- Six synthetic reference audio signals
- Stereo sample preservation
- Sample rate preservation
- Frame count preservation
- Exact sample equality
- Zero maximum absolute error
- Zero RMS error
- Processing of a final partial audio block
- Repeatable regression suite execution

Each complete audio regression run verifies
3964236 individual audio samples.

Two consecutive runs completed successfully.

The original unit test initializes the processor
with its default sample rate. A non-default rate
test is needed to independently verify assignment.

Future test coverage should include:

- Additional variable audio block sizes
- Explicit silence and impulse response tests
- Stereo channel isolation
- In-place processing
- Parameter boundary conditions
- Numerical stability
- Clipping and DC offset
- Engine state transitions
- Wet/dry mixing
- Bypass behavior
- Long-duration processing
- Invalid input handling
- Embedded and native output comparisons

The current regression suite establishes a
transparent passthrough baseline.

Effect-specific tests must be introduced when
signal destruction engines are implemented.

Hardware timing and audio fidelity require
separate validation.

## TEST-002 - Regression Build Freshness

The desktop regression suite executes existing
native build artifacts.

It does not automatically rebuild the native
application or verify that its executable
corresponds to the latest source changes.

Rebuild native targets before regression testing.

Recommended baseline verification:

    cmake --build build/native --clean-first

    .venv/bin/python scripts/test_desktop_lab.py

Early prerequisite failures may leave a previous
regression summary on disk.

Use the current process exit code and current
execution logs when evaluating test results.

Future improvements should include automatic
build verification, source revision recording
and stale report invalidation.

## LAB-001 - Audio Measurement Limitations

The current analysis utility requires matching
stereo 48000 Hz audio files.

It loads complete audio files into memory.

Dominant frequency detection uses FFT-bin
estimation and is not a precision frequency
tracking implementation.

Spectral analysis uses Welch estimation with
a maximum segment size of 8192 samples.

Residual measurements require aligned input
and output audio.

Residual error is not equivalent to a calibrated
THD+N measurement.

Full-scale sample counts do not measure
inter-sample true peaks.

The utility does not currently provide:

- Automatic latency alignment
- True-peak measurement
- Calibrated THD+N measurement
- Loudness normalization
- Physical audio interface calibration

Reports with identical output filenames may
overwrite previous reports.

Desktop measurements are suitable for initial
DSP engineering and comparative verification.

## LAB-002 - Desktop Environment Reproducibility

The Python laboratory uses a project-local
virtual environment and pinned package versions.

Direct dependencies and the installed dependency
snapshot are retained in the repository.

The dependency snapshot is not hash-locked.

System compiler, native library and Python
interpreter versions are documented but are
not independently pinned by the project.

Host operating system upgrades may require
virtual environment recreation.

Reference signal and rendered WAV checksums
are recorded by the regression suite.

The suite does not enforce byte-identical
artifact reproduction across runs or hosts.

Future improvements may include:

- Hash-locked Python dependencies
- Containerized desktop build environment
- Reference signal reproducibility checks
- Automated continuous integration
- Compiler and dependency version recording

## LIC-001 - Licensing

Original project licensing has not been selected.

Review upstream dependency licenses, particularly
DaisySP-LGPL, before incorporating dependent
algorithms into distributed firmware.

The current original DSP implementation does not
intentionally invoke DaisySP-LGPL algorithms.

Review actual linked dependencies and distribution
obligations before releasing firmware binaries.

Do not assume that inclusion of a dependency
grants unrestricted redistribution rights.
