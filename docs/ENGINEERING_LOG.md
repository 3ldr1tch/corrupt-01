# CORRUPT_01 Engineering Log

## Project Information

- Project: CORRUPT_01
- Project baseline: v0.0.3-dev
- Hardware revision: REV_00
- Firmware version: 0.0.1-dev
- Target: Daisy Seed3
- Development host: reb00t
- Host operating system: Garuda Linux
- Log established: 2026-12-10
- Last updated: 2026-12-10

## Development Milestones

| ID | Description | Status |
|----|-------------|--------|
| M00.1 | Workstation reconnaissance | Complete |
| M00.2 | Embedded toolchain installation | Complete |
| M00.3 | Daisy SDK acquisition | Complete |
| M00.4 | Reference firmware compilation | Complete |
| M00.5 | Project repository initialization | Complete |
| M00.6 | Desktop DSP laboratory | Complete |
| M00.7 | Audio engineering applications | Complete |
| M00.8 | First signal destruction engine | Pending |

## Verified Toolchain Baseline

- ARM GCC: 16.2.0
- Native GCC: 16.2.1
- ARM Binutils: 2.47.20260726
- GDB: 17.2
- GNU Make: 4.4.1
- CMake: 4.5.1
- Ninja: 1.13.2
- dfu-util: 0.11
- Host kernel: 7.3.8-1-garuda
- pkgconf: 3.0.11
- libsndfile: 1.2.2
- Python: 3.14.10

## Engineering History

### LOG-0001 - Project Concept

Defined CORRUPT_01 as a standalone experimental
audio destruction processor.

Established hackability, repairability, experimental
sound design and tactile performance as primary
design objectives.

### LOG-0002 - Platform Selection

Selected Daisy Seed3 as the initial prototype
platform.

Physical hardware validation remains pending.

### LOG-0003 - Development Environment

Established a Linux-native embedded development
environment on reb00t.

Installed ARM compiler, embedded libraries,
debugging tools and build utilities.

### LOG-0004 - SDK Acquisition

Cloned the official DaisyExamples repository with
recursive dependencies.

Confirmed Seed3 support in libDaisy v9.0.0.

### LOG-0005 - SDK Compilation

Successfully compiled libDaisy using ARM GCC 16.2.0.

DaisySP compilation initially failed because unused
variables in drip.cpp were promoted to errors.

### LOG-0006 - Compiler Compatibility

Resolved DaisySP compilation failure using:

    make OPT="-O3 -Wno-error=unused-but-set-variable"

No upstream source modifications were required.

Successfully generated both DaisySP static archives.

### LOG-0007 - Build Verification

Verified dependency artifacts and clean upstream
working trees.

Deferred GDB Python module incompatibility.

### LOG-0008 - Workstation Maintenance

Completed Garuda system update and reboot.

Verified compiler versions remained unchanged and
previously generated SDK artifacts were retained.

### LOG-0009 - Reference Firmware

Successfully compiled the official Daisy Blink
example.

Generated ELF, BIN, HEX and MAP artifacts.

Reference linker memory utilization:

| Region | Used | Capacity |
|--------|------|----------|
| FLASH | 68724 B | 128 KiB |
| SRAM | 12520 B | 512 KiB |
| RAM_D2 | 16 KiB | 288 KiB |
| BACKUP_SRAM | 12 B | 4 KiB |
| SDRAM | 0 B | 64 MiB |
| QSPIFLASH | 0 B | 8 MiB |

Firmware execution has not yet been tested.

### LOG-0010 - Repository Initialization

Created independent CORRUPT_01 Git repository.

Separated portable DSP engines from embedded
hardware-specific application code.

Added libDaisy and DaisySP as Git submodules.

Corrected dependency pinning order to ensure the
parent Git index records the intended revisions.

Verified all nested dependencies and clean
upstream working trees.

### LOG-0011 - Project Documentation

Established project README, ignore rules,
engineering log and known issue register.

Project branding and licensing remain undecided.

### LOG-0012 - Automated Dependency Build

Created scripts/build_dependencies.sh to automate
SDK initialization, revision verification,
compilation and artifact validation.

Successfully completed a clean dependency build
using the project's pinned Git submodules.

Verified artifacts:

- libdaisy.a
- libdaisysp.a
- libdaisysp-lgpl.a

Build logs are retained under build/logs/.

All observed compiler diagnostics matched the
previously established warning baseline.

Verified clean upstream working trees.

CORRUPT_01 no longer depends on the external
DaisyExamples repository for compilation.

### LOG-0013 - Original Firmware

Implemented the first original CORRUPT_01 firmware.

Firmware version: 0.0.1-dev

Created:

- firmware/src/main.cpp
- firmware/Makefile
- dsp/include/SignalProcessor.h

Initial firmware configuration:

- Stereo audio input and output
- 48000 Hz sample rate
- 32-bit floating-point sample processing
- 48-frame audio blocks
- Nominal 1 ms audio callback interval
- Transparent stereo passthrough
- Status LED heartbeat
- No dynamic allocation in the application audio callback

The portable DSP core contains no Daisy-specific
dependencies.

Successfully generated ARM firmware artifacts using
the independent project build environment.

Physical execution remains unverified.

### LOG-0014 - Firmware Verification

Verified firmware executable architecture:

- ELF 32-bit
- ARM EABI5
- Statically linked
- Debug information retained

Firmware linker memory utilization:

| Region | Used | Capacity | Utilization |
|--------|------|----------|-------------|
| FLASH | 73860 B | 128 KiB | 56.35% |
| DTCMRAM | 0 B | 128 KiB | 0.00% |
| SRAM | 12520 B | 512 KiB | 2.39% |
| RAM_D2 | 16 KiB | 288 KiB | 5.56% |
| RAM_D3 | 0 B | 64 KiB | 0.00% |
| BACKUP_SRAM | 12 B | 4 KiB | 0.29% |
| ITCMRAM | 0 B | 64 KiB | 0.00% |
| SDRAM | 0 B | 64 MiB | 0.00% |
| QSPIFLASH | 0 B | 8 MiB | 0.00% |

Internal flash consumption increased by 5136 bytes
relative to the official Blink reference firmware.

Remaining internal flash capacity: 57212 bytes.

Firmware ELF SHA-256:

    e831d0f220da3439303232f048c3ade49b9c5d54285b3fe7bb4abbd76b8700d8

This checksum records the observed development
artifact and is not a guarantee of deterministic
build output across environments.

All firmware diagnostics matched existing issues.

### LOG-0015 - Native DSP Verification

Created tests/test_signal_processor.cpp.

Compiled the portable DSP core using native
GCC 16.2.1 with C++17 and strict compiler warnings.

Verified executable architecture:

- ELF 64-bit
- x86-64
- Linux native executable

Test results:

| Test | Result |
|------|--------|
| Sample rate initialization | PASS |
| Left channel passthrough | PASS |
| Right channel passthrough | PASS |

Test process exit code: 0

Verified that the same portable DSP implementation
compiles for both ARM and x86-64 architectures.

Native execution confirms exact stereo passthrough
for the selected test samples.

Real-time performance, hardware operation and
physical audio fidelity remain unverified.

### LOG-0016 - Development Baseline

Verified project staging area, executable script
permissions, pinned submodule revisions and
whitespace validation.

Confirmed private GitHub commit identity.

Generated build artifacts are excluded from
version control.

Established the initial development baseline:

- Firmware version: 0.0.1-dev
- Hardware revision: REV_00
- Git tag: v0.0.1-dev
- Commit: 53f3ac0bfae59a2e6fb8f05a7561f318958dd832

Repository initialization deliverables are complete.

Verified successful push of the main branch and
annotated development tag to GitHub.

Next milestone: M00.6 - Desktop DSP laboratory.

The desktop laboratory will enable development,
auditioning and verification of portable signal
destruction engines before embedded deployment.

### LOG-0017 - Desktop Laboratory Environment

Completed desktop dependency reconnaissance.

Verified installed native compiler, CMake, Ninja,
pkgconf, libsndfile and FFmpeg.

Established a project-local Python virtual
environment using Python 3.14.10.

Verified Python dependencies:

| Dependency | Version |
|------------|---------|
| NumPy | 2.5.5 |
| SciPy | 1.18.1 |
| Matplotlib | 3.11.2 |
| SoundFile | 0.14.0 |

Package integrity verification completed with
no broken requirements.

Confirmed support for WAV and 32-bit floating-point
audio encoding.

Recorded direct and transitive Python dependencies:

- laboratory/requirements.txt
- laboratory/requirements-lock.txt

Verified virtual environment exclusion from Git.

SoX installation was deferred because the current
laboratory does not require it.

### LOG-0018 - Native Build Infrastructure

Created the root-level CMakeLists.txt.

Established an independent C++17 native build
using CMake and Ninja.

Exposed the portable DSP implementation through
the corrupt_dsp interface library.

Integrated native DSP verification with CTest.

Enabled strict compiler diagnostics and generation
of the compilation database.

Verified native executable:

    build/native/test_signal_processor

CTest results: 1/1 passed.

The embedded Makefile build remains independent
of the native CMake configuration.

### LOG-0019 - Reference Signal Generation

Created:

    laboratory/test_signals/generate_signals.py

Implemented synthetic audio reference generation.

All six reference signals were verified as stereo
48000 Hz floating-point WAV files using FFprobe.

| Signal | Frames | Duration |
|--------|--------|----------|
| Sine | 240000 | 5 s |
| Square | 240000 | 5 s |
| Frequency sweep | 480000 | 10 s |
| Impulse train | 240000 | 5 s |
| White noise | 240000 | 5 s |
| Synthetic breakbeat | 542118 | 11.294125 s |

The synthetic breakbeat uses a nominal tempo
of 170 BPM.

Recorded SHA-256 checksums for the generated
reference files.

Verified generated audio exclusion from Git.

### LOG-0020 - Native Audio Renderer

Created:

    laboratory/dsp/corrupt_render.cpp

Successfully compiled the native corrupt-render
application.

Verified x86-64 executable architecture and
dynamic linkage against libsndfile.so.1.

The renderer invokes the portable SignalProcessor
implementation using 48-frame processing blocks.

Initial breakbeat rendering results:

- Frames processed: 542118
- Samples compared: 1084236
- Audio duration: 11.294125 seconds
- Processing time: 0.064097 seconds
- Reported real-time factor: 176.203848
- Input peak: -6.00 dBFS
- Output peak: -6.00 dBFS
- Maximum absolute error: 0.0
- RMS error: 0.0
- Exact sample equality: PASS

Verified processing of the final partial block
containing six frames.

The reported rendering speed is a desktop
measurement, not an embedded DSP benchmark.

### LOG-0021 - Signal Analysis Utilities

Created:

    laboratory/analysis/analyze_audio.py

Implemented audio measurements including:

- Peak and RMS amplitude
- Crest factor
- DC offset
- Dominant frequency estimation
- Full-scale sample counts
- Waveform comparison
- Welch power spectrum estimation
- Residual error analysis
- Exact sample comparison

Implemented PNG and JSON report generation.

Verified report generation and JSON parsing.

Validated measurements against the known
stereo sine reference:

| Measurement | Left | Right |
|-------------|------|-------|
| Dominant frequency | 1000 Hz | 1500 Hz |
| Peak | -6.0000 dBFS | -6.0000 dBFS |
| RMS | -9.0103 dBFS | -9.0103 dBFS |
| Crest factor | 3.0103 dB | 3.0103 dB |
| Full-scale samples | 0 | 0 |
| Residual error | 0.0 | 0.0 |

All listed measurements matched expectations.

Breakbeat measurements:

| Measurement | Left | Right |
|-------------|------|-------|
| Dominant frequency | 68 Hz | 68 Hz |
| Peak | -6.0000 dBFS | -6.9809 dBFS |
| RMS | -22.1754 dBFS | -22.2305 dBFS |
| Crest factor | 16.1754 dB | 15.2496 dB |
| DC offset | 9.81470522e-04 | 9.77395178e-04 |

The measured breakbeat DC offset is present in
the original reference signal and is unchanged
by passthrough processing.

The analyzer is an engineering utility, not a
calibrated audio measurement instrument.

### LOG-0022 - Automated Desktop Regression Suite

Created:

    scripts/test_desktop_lab.py

Integrated native CTest execution, reference
signal generation, audio rendering, analysis,
sample verification and consolidated reporting.

Verified all six reference signals:

| Signal | Samples | Result |
|--------|---------|--------|
| Sine | 480000 | PASS |
| Square | 480000 | PASS |
| Frequency sweep | 960000 | PASS |
| Impulse train | 480000 | PASS |
| White noise | 480000 | PASS |
| Synthetic breakbeat | 1084236 | PASS |
| Total | 3964236 | PASS |

Regression execution results:

| Run | Tests passed | Samples verified | Duration |
|-----|--------------|------------------|----------|
| 01 | 6/6 | 3964236 | 14.030 s |
| 02 | 6/6 | 3964236 | 13.767 s |

Both runs completed with exit code 0.

Total sample comparisons across both runs: 7928472.

All reference signals passed exact sample equality.

Maximum absolute error: 0.0.

RMS error: 0.0.

Repeated execution verified handling of previously
generated regression artifacts.

Generated logs, renders, plots and JSON reports
are retained under build/regression/.

### LOG-0023 - Embedded Build Regression

Performed a clean embedded application rebuild.

Build exit code: 0.

Verified unchanged firmware size and linker
memory utilization relative to v0.0.1-dev.

| Measurement | Original | Current |
|-------------|----------|---------|
| Text | 72252 B | 72252 B |
| Data | 1608 B | 1608 B |
| BSS | 28012 B | 28012 B |
| FLASH | 73860 B | 73860 B |
| SRAM | 12520 B | 12520 B |
| RAM_D2 | 16 KiB | 16 KiB |

Internal flash utilization remains 56.35%.

Remaining internal flash capacity: 57212 bytes.

External SDRAM and QSPI flash remain unused.

All observed compiler diagnostics matched the
existing warning baseline.

Current firmware ELF SHA-256:

    e451f56faae2085ed01bd8dd3756145c872c0e79183fddea8fef1e804d524652

The ELF checksum differs from LOG-0014 despite
unchanged application source and memory utilization.

The cause has not been established.

Recorded BUILD-008 for firmware build
reproducibility investigation.

Successful compilation does not establish
functional equivalence or hardware operation.

### LOG-0024 - Desktop Laboratory Closeout

Completed final native clean rebuild.

Native build exit code: 0.

CTest results: 1/1 passed.

Verified no tracked changes under:

- firmware/
- dsp/
- lib/

Verified clean working trees for all nine
recursive Git submodules.

Tracked-file whitespace validation passed.

Established separate project and firmware
version identifiers:

- Intended project baseline: v0.0.2-dev
- Embedded firmware version: 0.0.1-dev
- Hardware revision: REV_00

Desktop laboratory engineering deliverables
are complete.

Final repository staging, commit, tag and
remote verification constitute milestone closeout.

Next milestone: M00.7 - Audio engineering applications.

Following workstation audio application setup,
development will proceed to M00.8 and the
first signal destruction engine, CRUSH.

### LOG-0025 - Desktop Laboratory Release

Completed repository closeout for M00.6.

Established the desktop DSP laboratory baseline:

- Project baseline: v0.0.2-dev
- Firmware version: 0.0.1-dev
- Hardware revision: REV_00
- Commit: f4501fb87499f6bd699d79f32150caa755999a71

Verified successful push of the main branch
and annotated v0.0.2-dev tag to GitHub.

Confirmed clean local working tree and
synchronization with origin/main.

### LOG-0026 - Audio Engineering Applications

Completed workstation audio application
reconnaissance and installation.

Verified installed package versions:

| Package | Version |
|---------|---------|
| ardour | 9.11-1 |
| audacity | 1:3.7.9-1 |
| carla | 2.5.10-4 |
| plugdata-bin | 0.9.3_2-4 |
| qpwgraph | 1.0.5-1 |
| alsa-utils | 1.2.16-1 |
| pipewire | 1:1.6.12-1 |
| pipewire-jack | 1:1.6.12-1 |
| wireplumber | 0.5.21-1 |

Reviewed the PlugData AUR package definition
before installation.

The reviewed package retrieves a precompiled
distribution from the upstream PlugData
GitHub release repository.

Ardour and PipeWire routing functionality
were exercised during subsequent verification.

Installation of Audacity, Carla and PlugData
was confirmed. Their complete application
and plugin functionality remains untested.

REW, KiCad and FreeCAD installation was
deferred until required by later milestones.

### LOG-0027 - USB Audio Interface Integration

Identified the primary desktop audio interface
as the PreSonus StudioLive AR22USB.

USB device identifier:

194f:0704

Verified ALSA device enumeration and operation
through the snd_usb_audio driver.

Observed USB interface capabilities:

- USB high-speed operation
- 22 audio capture channels
- 4 audio playback channels
- Asynchronous USB audio operation
- 24-bit capture samples
- 24-bit playback samples in 32-bit containers

Reported supported sample rates:

- 44100 Hz
- 48000 Hz
- 88200 Hz
- 96000 Hz

Verified automatic PipeWire Pro Audio profile
activation.

Observed both USB capture and playback
streams operating at approximately 48000 Hz.

The Logitech G733 headset remains the initial
stereo monitoring device.

The Behringer UMC404HD is associated with
the separate laptop workstation and was not
used for this verification.

Physical mixer channel mapping and analog
signal path verification remain pending.

### LOG-0028 - Audio Server Configuration

Verified PipeWire and JACK compatibility
operation with Ardour.

Recorded PipeWire clock configuration:

| Parameter | Value |
|-----------|-------|
| Clock rate | 48000 Hz |
| Allowed rates | 48000 Hz |
| Default quantum | 1024 frames |
| Minimum quantum | 32 frames |
| Maximum quantum | 2048 frames |
| Forced quantum | 0 |
| Forced rate | 0 |

Initial Ardour audio configuration used
a 4096-frame buffer.

Adjusted the Ardour buffer configuration
to 512 frames.

Verified active audio graph operation:

- Sample rate: 48000 Hz
- Active quantum: 512 frames
- Nominal buffer interval: 10.67 ms
- Audio graph errors during observed snapshots: 0

No separate JACK daemon was required.

The configured PipeWire default quantum
remains 1024 frames.

Observed active quantum and configured
default quantum are distinct measurements.

No persistent forced clock rate or quantum
was required.

Sustained audio performance and physical
round-trip latency remain unverified.

### LOG-0029 - Ardour Engineering Session

Established the dedicated audio engineering
session CORRUPT_01_LAB.

Session directory:

~/Projects/corrupt-audio-lab/CORRUPT_01_LAB/

Session configuration:

- Audio backend: JACK/PipeWire
- Sample rate: 48000 Hz
- Tempo: 170 BPM
- Time signature: 4/4
- Stereo master output
- Stereo reference track: 01_REFERENCE
- Stereo software track: 02_SOFTWARE
- Track gains: 0 dB
- Master gain: 0 dB
- Disk monitoring

Imported the synthetic breakbeat reference:

laboratory/test_signals/generated/06_breakbeat_170bpm.wav

Imported the corresponding software render:

laboratory/recordings/06_breakbeat_passthrough.wav

Both recordings were copied into the
Ardour session during import.

Verified both regions were visually aligned
at the session start.

Removed automatically assigned physical
capture connections from the engineering
playback tracks.

Verified stereo routing from both tracks
to the master output and from the master
output to the Logitech G733 headset.

No external analog audio loopback was
configured.

### LOG-0030 - Audio Auditioning and Null Test

Successfully auditioned the reference and
software-processed breakbeat recordings.

Subjective listening verification confirmed
successful playback of both recordings.

Performed stereo polarity cancellation
testing in Ardour.

Test configuration:

- Equal reference and software track gains
- Normal reference track polarity
- Inverted software track left polarity
- Inverted software track right polarity
- Simultaneous stereo playback
- No intentional signal processing plugins

Observed cancellation at the Ardour
master output meter.

The observed result is consistent with
the exact sample equality established
during M00.6 desktop regression testing.

A numerical DAW residual measurement
was not recorded.

The automated desktop regression suite
remains the authoritative exact sample
comparison mechanism.

Restored normal stereo polarity and
saved the engineering session.

Recorded session directory size: 26 MB.

Observed saved session file SHA-256:

dacb8eabe73696d8e1c46061e02658e952da4e46dc35f3de2bdebc73d8ff7072

The checksum identifies the observed
Ardour session file, not the complete
session directory.

The session is maintained outside the
primary source repository and requires
independent backup.

### LOG-0031 - Audio Engineering Laboratory Closeout

Created:

docs/AUDIO_LAB.md

Documented:

- Audio engineering application inventory
- Application installation procedures
- PipeWire clock configuration
- USB audio interface capabilities
- Ardour engineering session configuration
- Stereo audio routing
- Reference and processed audio auditioning
- Stereo polarity cancellation testing
- Diagnostic commands
- Session checksum and storage location
- Physical validation limitations

Updated the project README to include
the audio engineering environment.

Recorded the distinction between desktop
verification and physical hardware
validation.

No embedded firmware or portable DSP
source changes were required for M00.7.

Intended development baseline:

- Project baseline: v0.0.3-dev
- Firmware version: 0.0.1-dev
- Hardware revision: REV_00

Audio engineering laboratory deliverables
are complete.

Final repository verification, commit,
annotated tag and remote synchronization
constitute milestone closeout.

Next milestone: M00.8 - First signal
destruction engine.

The first engine will be CRUSH, implementing
controlled bit-depth reduction and sample-rate
degradation using the portable DSP core.

Development will proceed through algorithm
design, native implementation, automated
verification, audio rendering, subjective
auditioning and embedded compilation.

Physical deployment remains dependent on
Daisy Seed3 hardware availability.
