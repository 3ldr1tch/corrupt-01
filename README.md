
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

- Hardware revision: REV_00
- Firmware version: 0.0.1-dev
- Development phase: M00 - Pre-hardware development
- Target platform: Daisy Seed3
- Project status: Experimental prototype

### Current Capabilities

- Independent embedded firmware compilation
- Automated SDK dependency builds
- Pinned upstream dependencies
- Portable C++ DSP core
- Native Linux DSP verification
- Initial stereo passthrough firmware
- Engineering documentation and issue tracking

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

## Repository Structure

    corrupt-01/
    ├── firmware/      Embedded application
    ├── dsp/           Portable DSP engines
    ├── hardware/      Hardware design files
    ├── laboratory/    Desktop audio experimentation
    ├── lib/           Pinned upstream dependencies
    ├── scripts/       Build and development automation
    ├── tests/         Automated verification
    └── docs/          Engineering documentation

## Dependencies

| Dependency | Pinned revision |
|------------|-----------------|
| libDaisy v9.0.0 | 08087203debc646d3710ec8caa35bac6cf20ab5e |
| DaisySP | 599511b740f8f3a9b8db72a0642aa45b8a23c3a3 |

Dependencies are maintained as pinned Git submodules.

Recursive submodule initialization is required.

## Development Environment

Initial development is conducted on Linux using:

- ARM GNU Toolchain
- GCC / G++
- GNU Make
- CMake
- Git
- libDaisy
- DaisySP
- dfu-util
- OpenOCD
- GDB

### Verified Compiler Versions

- ARM GCC: 16.2.0
- Native GCC: 16.2.1

Other compiler versions may work but have not yet
been verified.

### Arch Linux / Garuda Linux

Install development dependencies:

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
        ninja

## Build Instructions

Run the following commands from the repository root
unless otherwise specified.

### Initialize Dependencies

    git submodule update --init --recursive

### Build SDK Dependencies

    ./scripts/build_dependencies.sh --clean

For an incremental dependency build:

    ./scripts/build_dependencies.sh

Dependency build logs are available under:

    build/logs/

### Build Embedded Firmware

    make -C firmware -j$(nproc)

Generated artifacts:

    firmware/build/CORRUPT_01.elf
    firmware/build/CORRUPT_01.bin
    firmware/build/CORRUPT_01.hex
    firmware/build/CORRUPT_01.map

The firmware currently targets internal flash.

Physical flashing and execution procedures will be
documented following hardware validation.

### Run Native DSP Tests

    mkdir -p build/tests

    g++ -std=c++17 \
        -Wall \
        -Wextra \
        -Werror \
        -pedantic \
        -O2 \
        -Idsp/include \
        tests/test_signal_processor.cpp \
        -o build/tests/test_signal_processor

    ./build/tests/test_signal_processor

Expected results:

    [PASS] Sample rate initialization
    [PASS] Left channel passthrough
    [PASS] Right channel passthrough

    All DSP tests passed.

## Development Roadmap

| Milestone | Description | Status |
|-----------|-------------|--------|
| M00.1 | Workstation reconnaissance | Complete |
| M00.2 | Embedded toolchain installation | Complete |
| M00.3 | Daisy SDK acquisition | Complete |
| M00.4 | Reference firmware compilation | Complete |
| M00.5 | Project repository initialization | Complete |
| M00.6 | Desktop DSP laboratory | Pending |
| M00.7 | Audio engineering applications | Pending |
| M00.8 | First signal destruction engine | Pending |

## Documentation

- [Engineering Log](docs/ENGINEERING_LOG.md)
- [Known Issues](docs/KNOWN_ISSUES.md)

## Licensing

Project licensing is pending.

Upstream dependencies retain their respective
licenses. Dependency inclusion does not establish
a license for original CORRUPT_01 source code.

---

CORRUPT_01 // REV_00
