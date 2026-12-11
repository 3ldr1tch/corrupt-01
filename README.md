# CORRUPT_01

**PROGRAMMABLE SIGNAL DESTRUCTION ENGINE**

> NOISE IS A MEDIUM. CHAOS IS A PARAMETER.
> THE MACHINE IS YOURS.

## Overview

CORRUPT_01 is an experimental electronic audio
processor designed for aggressive sound manipulation,
rhythmic deconstruction, and live performance.

The project explores the intersection of hacker
culture, underground electronic music, experimental
sound design, and DIY electronics.

## Development Status

- **Project baseline**: v0.0.3-dev
- Hardware revision: REV_00
- Firmware version: 0.0.1-dev
- Development phase: M00 - Pre-hardware development
- Target platform: Daisy Seed3
- Project status: Experimental prototype

### Current Capabilities

- Independent embedded firmware compilation
- Automated SDK dependency builds
- Pinned upstream dependencies
- Portable C++17 DSP core
- Initial stereo passthrough firmware
- Native Linux CMake/Ninja build environment
- Automated CTest verification
- Isolated Python DSP laboratory
- Synthetic reference audio generation
- Native stereo WAV processing
- Waveform and spectral analysis
- Audio residual and amplitude measurements
- PNG and JSON engineering reports
- Automated end-to-end audio regression testing
- Engineering documentation and issue tracking
- PipeWire/JACK audio engineering environment
- Multichannel USB audio interface integration
- Dedicated Ardour engineering session
- Reference and processed audio A/B auditioning
- Stereo polarity cancellation testing
- Experimental DSP prototyping environment

Physical hardware validation remains pending.

Signal destruction engines are not yet implemented.

## Design Objectives

- Hackable and repairable hardware
- Accessible firmware and hardware documentation
- Tactile, performance-oriented controls
- Experimental signal processing
- Controlled instability and sonic destruction
- No mandatory cloud services or accounts
- Reproducible development and build workflows

## Planned Signal Engines

| Engine | Function |
|--------|----------|
| CRUSH | Bit-depth and sample-rate degradation |
| OVERLOAD | Clipping, saturation and waveshaping |
| STUTTER | Rhythmic buffer retriggering |
| SHRED | Buffer slicing and rearrangement |
| MUTATE | Controlled parameter mutation |

Additional processing engines may be introduced
as development progresses.

## Prototype Specifications

The following are preliminary design targets:

- Daisy Seed3 embedded audio platform
- Stereo audio input and output
- 48 kHz initial processing sample rate
- 32-bit floating-point DSP
- Four primary parameter controls
- Dedicated engine selection buttons
- BYPASS and MUTATE controls
- LED status indicators
- USB firmware programming
- MIDI synchronization in a later revision

Specifications are subject to hardware validation.

## Software Architecture

The portable DSP core is separated from the embedded
hardware interface. This allows signal processing
engines to be developed and tested on Linux before
deployment to the Daisy platform.

The same DSP implementation is compiled for native
Linux and embedded ARM targets.

Current embedded configuration:

- Sample rate: 48000 Hz
- Channels: 2
- Audio block size: 48 frames
- Nominal callback interval: 1 ms
- Processing mode: Transparent passthrough

The callback interval does not represent measured
end-to-end audio latency.

Desktop dependencies are not required by the
embedded firmware build.

## Repository Structure

```text
corrupt-01/
├── CMakeLists.txt
├── firmware/
│   ├── include/
│   ├── src/
│   └── Makefile
├── dsp/
│   ├── include/
│   └── src/
├── hardware/
│   ├── schematics/
│   ├── pcb/
│   ├── enclosure/
│   └── bom/
├── laboratory/
│   ├── analysis/
│   ├── dsp/
│   ├── recordings/
│   ├── test_signals/
│   ├── requirements.txt
│   └── requirements-lock.txt
├── lib/
├── scripts/
├── tests/
└── docs/
```

## Dependencies

### Embedded SDK

| Dependency | Pinned revision |
|------------|-----------------|
| libDaisy v9.0.0 | 08087203debc646d3710ec8caa35bac6cf20ab5e |
| DaisySP | 599511b740f8f3a9b8db72a0642aa45b8a23c3a3 |

Dependencies are maintained as pinned Git submodules.

Recursive submodule initialization is required.

### Desktop Laboratory

| Dependency | Verified version |
|------------|------------------|
| GCC / G++ | 16.2.1 |
| CMake | 4.5.1 |
| Ninja | 1.13.2 |
| pkgconf | 3.0.11 |
| libsndfile | 1.2.2 |
| Python | 3.14.10 |
| NumPy | 2.5.5 |
| SciPy | 1.18.1 |
| Matplotlib | 3.11.2 |
| SoundFile | 0.14.0 |

Python dependencies are installed in a project-local
virtual environment.

Direct dependencies are recorded in:

    laboratory/requirements.txt

The complete installed Python dependency snapshot
is recorded in:

    laboratory/requirements-lock.txt

The snapshot pins package versions but does not
provide cryptographic package hash verification.

## Development Environment

Initial development is conducted on Linux using:

- ARM GNU Toolchain
- GCC / G++
- GNU Make
- CMake
- Ninja
- Git
- libDaisy
- DaisySP
- dfu-util
- OpenOCD
- GDB
- Python
- libsndfile
- FFmpeg

### Verified Compiler Versions

- ARM GCC: 16.2.0
- Native GCC: 16.2.1

Other compiler versions may work but have not yet
been verified.

### Arch Linux / Garuda Linux

Install development dependencies:

```bash
sudo pacman -S --needed \
    git \
    base-devel \
    arm-none-eabi-gcc \
    arm-none-eabi-binutils \
    arm-none-eabi-newlib \
    arm-none-eabi-gdb \
    dfu-util \
    openocd \
    cmake \
    ninja \
    pkgconf \
    libsndfile \
    python \
    python-pip \
    ffmpeg
```

## Build Instructions

Run commands from the repository root unless
otherwise specified.

Examples use Bash-compatible shell syntax.

### Initialize Dependencies

```bash
git submodule update --init --recursive
```

### Build SDK Dependencies

```bash
./scripts/build_dependencies.sh --clean
```

For an incremental dependency build:

```bash
./scripts/build_dependencies.sh
```

Dependency build logs are available under:

    build/logs/

### Build Embedded Firmware

```bash
make -C firmware -j$(nproc)
```

For Fish:

```fish
make -C firmware -j(nproc)
```

Generated artifacts:

- firmware/build/CORRUPT_01.elf
- firmware/build/CORRUPT_01.bin
- firmware/build/CORRUPT_01.hex
- firmware/build/CORRUPT_01.map

The firmware currently targets internal flash.

Physical flashing and execution procedures will be
documented following hardware validation.

### Initialize Python Laboratory

```bash
python -m venv .venv

.venv/bin/python -m pip install \
    -r laboratory/requirements-lock.txt

.venv/bin/python -m pip check
```

Virtual environment activation is optional when
invoking its Python interpreter directly.

### Build Native DSP Laboratory

```bash
cmake -S . -B build/native -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=ON

cmake --build build/native
```

Generated native executables:

- build/native/test_signal_processor
- build/native/corrupt-render

### Run Native DSP Tests

```bash
ctest --test-dir build/native --output-on-failure
```

Direct execution:

```bash
./build/native/test_signal_processor
```

Expected results:

```text
[PASS] Sample rate initialization
[PASS] Left channel passthrough
[PASS] Right channel passthrough

All DSP tests passed.
```

## Desktop DSP Laboratory

### Generate Reference Signals

```bash
.venv/bin/python \
    laboratory/test_signals/generate_signals.py
```

Generated reference audio uses stereo 48 kHz
32-bit floating-point WAV files.

| Signal | Duration |
|--------|----------|
| Sine wave | 5 seconds |
| Square wave | 5 seconds |
| Frequency sweep | 10 seconds |
| Impulse train | 5 seconds |
| White noise | 5 seconds |
| Synthetic 170 BPM breakbeat | 11.294125 seconds |

Generated files are stored under:

    laboratory/test_signals/generated/

Reference signals are intended for engineering
measurements. Use conservative monitoring levels
when auditioning test tones, impulses and noise.

### Render Audio

```bash
./build/native/corrupt-render \
    laboratory/test_signals/generated/06_breakbeat_170bpm.wav \
    laboratory/recordings/06_breakbeat_passthrough.wav
```

The native renderer processes audio through the
same portable DSP implementation used by the
embedded firmware.

The current renderer uses 48-frame processing
blocks and supports the final partial block.

### Analyze Audio

```bash
.venv/bin/python \
    laboratory/analysis/analyze_audio.py \
    laboratory/test_signals/generated/06_breakbeat_170bpm.wav \
    laboratory/recordings/06_breakbeat_passthrough.wav \
    --zoom-ms 250 \
    --require-exact
```

Analysis reports include:

- Peak and RMS amplitude
- Crest factor
- DC offset
- Dominant frequency estimate
- Full-scale sample counts
- Waveform comparison
- Frequency spectrum comparison
- Residual error measurements
- Exact sample equality

Reports are generated in PNG and JSON formats.

Default report directory:

    build/analysis/

Omit --require-exact when analyzing intentional
signal transformations.

### Run Complete Desktop Regression Suite

Build the native targets before running:

```bash
.venv/bin/python scripts/test_desktop_lab.py
```

The suite performs:

- Native CTest verification
- Reference signal regeneration
- Rendering of all six reference signals
- Exact sample comparison
- Analysis report generation
- SHA-256 artifact recording
- Consolidated regression reporting

Generated artifacts:

```text
build/regression/
├── logs/
├── renders/
├── reports/
└── regression_summary.json
```

The suite returns a nonzero exit code on failure.

### Verified Passthrough Baseline

| Reference signal | Samples verified |
|------------------|------------------|
| Sine wave | 480000 |
| Square wave | 480000 |
| Frequency sweep | 960000 |
| Impulse train | 480000 |
| White noise | 480000 |
| Synthetic breakbeat | 1084236 |
| Total | 3964236 |

All six reference signals passed exact sample
comparison during two consecutive regression runs.

- Maximum absolute error: 0.0
- RMS error: 0.0
- Tests passed: 6/6
- Tests failed: 0

Desktop verification does not establish embedded
real-time performance or physical audio fidelity.

### Generated Artifacts

Build outputs, virtual environments, generated
reference audio, recordings and analysis reports
are excluded from version control.

Source code and dependency manifests are retained.

## Audio Engineering Laboratory

The desktop DSP laboratory is complemented by a
dedicated audio engineering environment for
subjective listening, signal comparison and
future physical hardware validation.

### Engineering Applications

| Application | Version | Purpose |
|-------------|---------|---------|
| Ardour | 9.11 | Audio engineering sessions |
| Audacity | 3.7.9 | Waveform inspection |
| Carla | 2.5.10 | Audio plugin hosting |
| PlugData | 0.9.3-2 | Experimental DSP prototyping |
| qpwgraph | 1.0.5 | Audio routing |
| PipeWire | 1.6.12 | Audio server |
| WirePlumber | 0.5.21 | Audio session management |

These applications are not required to compile
the embedded firmware or portable DSP core.

### Audio Hardware

The development workstation uses a PreSonus
StudioLive AR22USB audio interface.

Verified digital interface capabilities:

- 22 USB audio capture channels
- 4 USB audio playback channels
- 24-bit audio resolution
- PipeWire Pro Audio profile
- Active 48000 Hz operation

A Logitech G733 headset provides initial
stereo monitoring.

Physical channel mapping, analog calibration
and external hardware loopback measurements
remain pending.

### Engineering Session

A dedicated Ardour session has been established:

- Session: CORRUPT_01_LAB
- Backend: JACK/PipeWire
- Sample rate: 48000 Hz
- Observed active buffer: 512 frames
- Tempo: 170 BPM
- Reference track: 01_REFERENCE
- Processed track: 02_SOFTWARE

The session is maintained outside the primary
source repository.

Reference and software-processed breakbeat
recordings were successfully auditioned.

Stereo polarity cancellation was observed
at the Ardour master meter.

Exact sample equality remains independently
verified by the automated desktop regression
suite.

The observed buffer interval does not establish
physical round-trip latency.

See [Audio Engineering Laboratory](docs/AUDIO_LAB.md)
for installation, configuration, routing,
auditioning and verification procedures.

## Development Roadmap

| Milestone | Description | Status |
|-----------|-------------|--------|
| M00.1 | Workstation reconnaissance | Complete |
| M00.2 | Embedded toolchain installation | Complete |
| M00.3 | Daisy SDK acquisition | Complete |
| M00.4 | Reference firmware compilation | Complete |
| M00.5 | Project repository initialization | Complete |
| M00.6 | Desktop DSP laboratory | Complete |
| **M00.7** | Audio engineering applications | Complete |
| M00.8 | First signal destruction engine | Pending |

## Documentation

- [Engineering Log](docs/ENGINEERING_LOG.md)
- [Known Issues](docs/KNOWN_ISSUES.md)
- [Audio Engineering Laboratory](docs/AUDIO_LAB.md)

## Licensing

Project licensing is pending.

Upstream dependencies retain their respective
licenses. Dependency inclusion does not establish
a license for original CORRUPT_01 source code.

---

CORRUPT_01 // REV_00
