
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
| DBG-001 | GDB Python module incompatibility | Deferred |
| HW-001 | Physical hardware validation | Pending |
| ARCH-001 | Internal flash capacity | Review |
| TEST-001 | Limited DSP test coverage | Open |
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

## ARCH-001 - Internal Flash Capacity

The reference Blink firmware occupies 52.43%
of the internal flash linker region.

CORRUPT_01 firmware 0.0.1-dev occupies:

- Used: 73860 bytes
- Capacity: 131072 bytes
- Remaining: 57212 bytes
- Utilization: 56.35%

External SDRAM and QSPI flash remain unused.

Monitor internal flash consumption as additional
processing engines are implemented.

Evaluate external QSPI execution and bootloader
requirements as firmware complexity increases.

## TEST-001 - DSP Test Coverage

Initial native DSP tests pass successfully.

Verified behavior:

- Sample rate initialization
- Left channel passthrough
- Right channel passthrough

Current tests use a small, fixed set of samples.

Future test coverage should include:

- Variable audio block sizes
- Silence and impulse responses
- Stereo channel isolation
- In-place processing
- Parameter boundary conditions
- Numerical stability
- Clipping and DC offset
- Engine state transitions
- Wet/dry mixing
- Bypass behavior
- Long-duration processing
- Embedded and native output comparisons

Hardware timing and audio fidelity require
separate validation.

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
