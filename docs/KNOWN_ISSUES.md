# CORRUPT_01 Known Issues

Last updated: 2026-12-11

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
| TEST-003 | Automated effect-specific audio regression | Open |
| DSP-001 | Parameter smoothing and transition artifacts | Open |
| DSP-002 | Concurrent parameter update safety | Open |
| DSP-003 | Input-level sensitivity and output headroom | Review |
| LAB-001 | Audio measurement limitations | Review |
| LAB-002 | Desktop environment reproducibility | Review |
| LAB-003 | Physical audio interface validation | Pending |
| LAB-004 | Engineering session backup and reproducibility | Review |
| LAB-005 | Audio application and runtime validation | Review |
| LAB-006 | Renderer output failure handling | Review |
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

## LAB-003 - Physical Audio Interface Validation

The PreSonus StudioLive AR22USB has been
successfully enumerated and integrated into
the workstation audio environment.

Verified capabilities:

- USB high-speed operation
- ALSA snd_usb_audio driver operation
- PipeWire Pro Audio profile
- 22 USB capture channels
- 4 USB playback channels
- 24-bit audio sample resolution
- Active 48000 Hz USB audio streams

Physical mixer channel mapping has not
been independently verified.

Pending validation includes:

- USB playback to physical output mapping
- Physical input to USB capture mapping
- Analog input and output gain calibration
- External hardware loopback routing
- Analog noise floor measurements
- Frequency response measurements
- Physical round-trip latency measurements
- Audio interface clipping thresholds
- Calibrated distortion measurements
- Daisy Seed3 voltage and level compatibility

The Logitech G733 headset is currently used
for desktop stereo auditioning.

Successful USB audio stream operation does
not establish analog signal path fidelity.

Before connecting prototype hardware:

- Verify physical input and output routing.
- Verify compatible signal voltage levels.
- Disable phantom power on relevant inputs.
- Establish conservative monitoring levels.
- Prevent unintended audio feedback loops.

This issue does not block native DSP
algorithm development.

Resolve during physical audio laboratory
and prototype hardware integration.

## LAB-004 - Engineering Session Backup and Reproducibility

The dedicated Ardour engineering session
is maintained outside the CORRUPT_01
source repository.

Session directory:

~/Projects/corrupt-audio-lab/CORRUPT_01_LAB/

Observed directory size at M00.7 closeout:

26 MB

The session contains local audio copies,
routing configuration and session metadata.

The saved Ardour session file checksum
was recorded in the engineering log and
audio laboratory documentation.

The recorded checksum does not cover
the complete session directory.

Git repository synchronization does not
provide backup of the external Ardour
session or its associated audio files.

The session can be reconstructed using
the documented configuration and generated
reference recordings.

Reconstruction has not yet been independently
tested on another workstation.

Future improvements:

- Independent session directory backup
- Reusable Ardour engineering template
- Session configuration export
- Portable audio routing documentation
- Session restoration verification
- Session migration testing
- Complete session artifact manifest

Generated audio and workstation-specific
session artifacts should remain separate
from portable DSP source code.

This issue does not block native DSP
development.

## LAB-005 - Audio Application and Runtime Validation

The workstation audio engineering application
stack has been installed and documented.

Verified application and routing behavior:

- Ardour JACK/PipeWire connectivity
- Stereo audio playback
- Reference and processed audio auditioning
- Stereo polarity cancellation at the master meter
- PipeWire audio graph inspection
- USB audio interface stream activation

Audacity, Carla and PlugData installation
has been confirmed.

Complete functional verification of these
applications and their plugin formats
remains pending.

Observed audio graph configuration:

- Sample rate: 48000 Hz
- Active quantum: 512 frames
- Default configured quantum: 1024 frames
- Nominal active buffer interval: 10.67 ms

No audio graph errors were observed during
the recorded active graph snapshots.

Snapshot observations do not establish
long-duration audio stability.

Pending validation includes:

- Audacity recording and analysis workflows
- Carla plugin hosting
- PlugData standalone operation
- PlugData plugin integration
- Sustained audio graph performance
- Audio dropout and xrun monitoring
- CPU load under complex DSP workloads
- Lower buffer size stability
- Audio device reconnection behavior
- Sample rate negotiation behavior
- Quantitative DAW residual measurements

The observed Ardour null test provides
complementary meter-level verification.

The automated desktop regression suite
remains the authoritative mechanism for
exact sample comparison.

REW installation and calibrated physical
measurement procedures remain deferred.

This issue does not block initial CRUSH
algorithm implementation.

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


---

## M00.8 - CRUSH Development Issue Updates

Recorded: 2026-12-11

Project baseline: v0.0.4-dev

The following supplemental findings update
existing issue records without removing
historical engineering observations.

### HW-001 - CRUSH Hardware Validation Update

The integrated CRUSH firmware compiles
and links successfully for ARM Cortex-M7.

Physical execution remains unverified.

Additional CRUSH-specific validation:

- Embedded quantization correctness
- Embedded sample-and-hold timing
- Native and embedded numerical equivalence
- Stereo channel isolation
- Audio callback execution time
- Worst-case DSP processing load
- Sustained realtime audio stability
- Parameter adjustment during processing
- Engine selection during processing
- Digital bypass transitions
- Wet/dry adjustment during processing
- Analog input-level sensitivity
- Physical codec output headroom
- Audible transition artifacts

The current firmware initializes with
EngineType::None selected.

Physical engine selection and parameter
controls remain unimplemented.

Successful compilation and linked DSP
symbols do not establish functional
embedded effect processing.

Resolve during physical hardware bring-up
and subsequent control integration.

Status: Pending.

### ARCH-001 - CRUSH Memory Utilization Update

Verified embedded firmware memory usage:

| Resource | Previous | Current | Change |
|----------|----------|---------|--------|
| Internal flash | 73860 B | 74684 B | +824 B |
| SRAM | 12520 B | 12568 B | +48 B |
| RAM_D2 | 16 KiB | 16 KiB | 0 B |

Current internal flash capacity:

131072 bytes.

Current internal flash utilization:

56.98 percent.

Remaining internal flash capacity:

56388 bytes.

External SDRAM and QSPI flash remain unused.

The current firmware does not invoke all
available engine configuration functions.

Linker garbage collection removes unused
functions from the executable.

Consequently, the observed memory increase
does not represent the complete eventual
cost of CRUSH hardware integration.

Additional engines, control interfaces,
buffer-based algorithms and persistent
storage may increase memory requirements.

Continue monitoring memory utilization
at each development baseline.

Status: Review.

### TEST-001 - Expanded DSP Coverage Update

CRUSH development introduced three native
automated DSP test suites.

| Test suite | Assertions passed |
|------------|-------------------|
| Quantization | 44/44 |
| Sample-and-hold | 23/23 |
| SignalProcessor integration | 46/46 |
| Total | 113/113 |

Verified native CTest result: 3/3 passed.

Expanded verification includes:

- Non-default sample rate initialization
- Parameter boundary conditions
- Invalid parameter handling
- Quantization rounding
- Quantization saturation
- Quantization monotonicity
- Nonfinite input handling
- Stereo channel isolation
- Sample-and-hold timing
- All 256 supported hold lengths
- Block boundary independence
- In-place processing
- Engine selection
- Engine state reset
- Wet/dry mixing
- Digital bypass
- Dry mix state advancement
- Processor reinitialization

Additional desktop verification:

| Validation | Result |
|------------|--------|
| Invalid CLI arguments | 14/14 |
| Passthrough regression | 6/6 |
| Python/C++ equivalence | 6/6 |
| Digital transparency | 2/2 |

Total exact audio sample comparisons
across final validation groups:

8789164.

Maximum absolute error: 0.0.

RMS error: 0.0.

Remaining verification requirements:

- Extended-duration DSP stress testing
- Randomized parameter testing
- Additional variable block sizes
- Parameter transition behavior
- Concurrent parameter updates
- Automated effect-specific audio regression
- Embedded numerical equivalence
- Embedded realtime performance
- Physical audio fidelity

Existing native test coverage is
substantially expanded but does not
establish complete DSP correctness
under all operating conditions.

Status: Mitigated.

### BUILD-008 - CRUSH Artifact Identification Update

Recorded both ELF and raw BIN checksums
for the integrated CRUSH firmware.

ELF SHA-256:

6446420bc7a52f9b94240d4e14d651a0f2bda9a43b2fb0b5f7329af2035737df

BIN SHA-256:

b2561b9450305f5690c87797bcb087722fa06198303045e027017a1886906371

These checksums identify the observed
development artifacts.

The current firmware contains substantive
source changes relative to the previous
passthrough baseline.

Checksum differences between these
development baselines are therefore
expected.

No repeated identical-source CRUSH build
comparison has been completed.

The previously observed reproducibility
issue remains unresolved.

Status: Review.

---

## TEST-003 - Automated Effect-Specific Audio Regression

Status: Open.

The automated desktop regression script
currently verifies native CTest execution
and six transparent passthrough recordings.

CRUSH-specific audio equivalence tests
were performed separately.

Verified independent Python and native
C++ output equivalence for:

- 4-bit quantization with hold lengths
  of 64, 128 and 256 frames.
- 8-bit quantization with hold lengths
  of 64, 128 and 256 frames.

All six configurations passed exact
numerical sample comparison.

Digital bypass and zero wet mix were
also verified separately using maximum
supported degradation settings.

The effect-specific audio verification
procedures are not currently integrated
into scripts/test_desktop_lab.py.

The real-world NANA source recording
is maintained locally and is not a
version-controlled test fixture.

Future improvements:

- Retain an independent Python reference
  implementation in the repository.
- Generate deterministic effect-specific
  reference audio fixtures.
- Automate Python/C++ comparisons.
- Automate bypass transparency tests.
- Automate zero wet mix transparency tests.
- Automate negative renderer CLI tests.
- Consolidate effect-specific reports.
- Record source and executable revisions.
- Integrate tests into future CI workflows.

Avoid requiring copyrighted or externally
sourced recordings for automated regression.

The existing desktop regression suite
must remain operational while expanding
effect-specific coverage.

This issue does not block the initial
CRUSH development release.

## DSP-001 - Parameter Smoothing and Transition Artifacts

Status: Open.

CRUSH parameters are currently applied
without temporal smoothing.

Changes to bit depth or hold length
reset the engine sample-and-hold state.

Engine selection and bypass transitions
also reset processing state.

Wet/dry mix changes are applied directly.

Potential audible consequences:

- Abrupt waveform discontinuities
- Clicks during parameter adjustment
- Pops during bypass transitions
- Zipper noise during control movement
- Unexpected sample capture timing
- Abrupt changes in perceived amplitude

These effects have not been systematically
measured or auditioned during continuous
parameter adjustment.

Some discontinuities may be desirable
within an experimental signal destruction
instrument.

Uncontrolled transition artifacts should
be distinguished from intentional sonic
behavior.

Future investigation:

- ADC input filtering
- Parameter hysteresis
- Wet/dry gain smoothing
- Short transition crossfades
- Engine switching behavior
- Bypass switching behavior
- Sample capture boundary updates
- Parameter response curves
- Interaction with future MUTATE behavior

Bit depth and hold length are discrete
parameters and require different treatment
from continuous gain controls.

Do not introduce smoothing that eliminates
the intended CRUSH sonic characteristics.

Resolve during physical control integration
and realtime auditioning.

## DSP-002 - Concurrent Parameter Update Safety

Status: Open.

The portable DSP implementation currently
assumes serialized parameter updates and
audio processing.

Parameter setters may modify engine state
that is also accessed during processing.

No synchronization mechanism is currently
implemented for concurrent access.

The native offline renderer configures
parameters before audio processing begins.

The embedded firmware does not yet expose
physical parameter adjustment.

Future ADC, GPIO, MIDI and MUTATE
integration may introduce concurrent
control and audio processing contexts.

Unsynchronized access may result in:

- C++ data races
- Inconsistent parameter state
- Unexpected engine resets
- Invalid intermediate processing state
- Unpredictable audio behavior

Future implementation requirements:

- Define ownership of DSP processing state.
- Separate control acquisition from DSP state.
- Transfer parameter updates safely.
- Apply coherent updates at defined boundaries.
- Avoid blocking operations in audio callbacks.
- Avoid dynamic allocation in audio callbacks.
- Verify behavior under rapid parameter changes.

Potential approaches include lock-free
parameter transfer, bounded command queues
or audio-thread-owned parameter snapshots.

The final synchronization architecture
has not been selected.

Do not introduce blocking mutex acquisition
into the realtime audio processing path.

Resolve before enabling asynchronous
physical parameter control.

## DSP-003 - Input-Level Sensitivity and Output Headroom

Status: Review.

CRUSH uses signed uniform quantization
with normalized input saturation.

Quantization behavior is dependent on
input signal amplitude.

Real-world audio auditioning demonstrated
that high-amplitude drum recordings may
produce less pronounced perceived
degradation than quieter synthetic
reference material.

Input attenuation increased the perceived
degradation during initial experiments.

Automatic makeup gain did not produce
the desired subjective improvement.

The proposed SIGNAL STARVE parameter
remains deferred.

Signed quantization has asymmetric
positive and negative output limits.

At low bit depths this may contribute
to signal-dependent DC offset.

Some real-world 4-bit and 2-bit renders
reached digital full scale.

No physical codec headroom measurements
have been performed.

Potential investigation areas:

- Analog input gain staging
- Normalized DSP input levels
- Quantization threshold behavior
- Output peak and true-peak measurements
- Signal-dependent DC offset
- Perceived loudness differences
- Optional input attenuation
- Optional output gain compensation
- Output protection strategies
- Interaction with future OVERLOAD processing

Digital full-scale samples do not
independently establish analog clipping.

Physical analog gain and voltage
compatibility must be verified before
connecting external equipment.

The final gain architecture should
preserve aggressive signal destruction
without introducing unintended hardware
overload.

No automatic gain normalization,
DC blocking or output limiting has
been added to CRUSH.

## LAB-006 - Renderer Output Failure Handling

Status: Review.

The native audio renderer validates
arguments before processing and refuses
existing output files.

Input and output audio operations are
checked for errors.

However, an interrupted or failed render
may leave a partial output file.

The renderer does not currently remove
incomplete output artifacts automatically.

A subsequent render using the same output
path may fail because the partial file
already exists.

The output existence check and subsequent
file creation are not an atomic operation.

Concurrent renderer processes targeting
the same output path may therefore
encounter a race condition.

Future improvements:

- Write output to a temporary file.
- Verify complete frame count.
- Verify successful output finalization.
- Publish completed output atomically.
- Preserve existing output files.
- Clean up incomplete temporary artifacts.
- Test simulated write failures.
- Test interrupted rendering.
- Test concurrent output creation.

The renderer is currently intended for
single-user local engineering workflows.

This issue does not affect verified
successful render results.

It does not block the initial CRUSH
development release.
