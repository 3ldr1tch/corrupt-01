
# CORRUPT_01 Engineering Log

## Project Information

- Project: CORRUPT_01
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
| M00.6 | Desktop DSP laboratory | Pending |
| M00.7 | Audio engineering applications | Pending |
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

Firmware binary SHA-256:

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
- Intended Git tag: v0.0.1-dev

Repository initialization deliverables are complete.

Next milestone: M00.6 - Desktop DSP laboratory.

The desktop laboratory will enable development,
auditioning and verification of portable signal
destruction engines before embedded deployment.
