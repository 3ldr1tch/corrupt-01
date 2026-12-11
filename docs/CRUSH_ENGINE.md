
# CORRUPT_01 // CRUSH_001

## Engine Specification

| Property | Value |
|----------|-------|
| Engine identifier | CRUSH_001 |
| Engine name | CRUSH |
| Project baseline | v0.0.4-dev |
| Hardware revision | REV_00 |
| Development status | Desktop validated |
| Embedded compilation | Passed |
| Hardware validation | Pending |

## 1. Purpose

CRUSH is the first signal destruction engine
implemented for CORRUPT_01.

The engine combines controlled bit-depth
reduction and sample-rate degradation to
produce aggressive digital audio artifacts.

Intended sonic characteristics include:

- Quantization distortion
- Digital noise and texture
- Vintage sampler degradation
- Industrial percussion processing
- Chiptune-like tonal characteristics
- Aggressive aliasing
- Extreme sample-and-hold distortion
- Rhythmic signal fragmentation

CRUSH intentionally produces artifacts that
conventional audio processing attempts to
eliminate.

The engine prioritizes deterministic behavior,
low computational overhead, portability and
creative control.

## 2. Implementation Architecture

Source files:

- dsp/include/engines/CrushEngine.h
- dsp/src/engines/CrushEngine.cpp

Signal processing integration:

- dsp/include/SignalProcessor.h
- dsp/src/SignalProcessor.cpp

Desktop renderer:

- laboratory/dsp/corrupt_render.cpp

Automated tests:

- tests/test_crush_engine.cpp
- tests/test_crush_hold.cpp
- tests/test_signal_processor.cpp

The portable DSP implementation is shared
between native desktop applications and
embedded ARM firmware.

The engine does not directly depend on
Daisy hardware APIs.

The processing path does not intentionally
perform dynamic memory allocation.

## 3. Audio Configuration

| Parameter | Value |
|-----------|-------|
| Nominal sample rate | 48000 Hz |
| Audio channels | 2 |
| Internal sample format | Float32 |
| Nominal block size | 48 frames |
| Nominal block interval | 1 ms |
| Processing topology | Stereo |
| Quantization timing | Shared |
| Held sample values | Independent per channel |

The nominal block interval does not represent
measured end-to-end audio latency.

The physical codec sample rate remains
unchanged during CRUSH processing.

Sample-rate degradation is implemented
through sample-and-hold processing.

## 4. Signal Flow

    Stereo input
         |
         +-------------------------+
         |                         |
         v                         |
    Bit-depth reduction            |
         |                         |
         v                         |
    Stereo sample-and-hold         |
         |                         |
         v                         v
      Wet signal                Dry signal
         |                         |
         +------------+------------+
                      |
                Wet/dry mixer
                      |
                      v
                 Stereo output

Bypass and engine selection are managed
by the SignalProcessor integration layer.

## 5. Bit-Depth Reduction

Supported bit-depth range:

- Minimum: 2 bits
- Maximum: 16 bits
- Default: 16 bits

The quantizer uses signed uniform
quantization.

For bit depth b:

    S = 2^(b - 1)

    q(x) = clamp(round(x * S), -S, S - 1) / S

Input values are bounded to the normalized
audio range before quantization.

Rounding uses nearest-integer rounding
with halfway values rounded away from zero.

Nonfinite quantizer inputs produce zero.

The signed quantization range is asymmetric.

The negative endpoint can reach -1.0.

The positive endpoint is:

    1.0 - (1.0 / S)

Examples:

| Bit depth | Levels | Quantization step |
|-----------|--------|-------------------|
| 16 | 65536 | 0.000030517578125 |
| 12 | 4096 | 0.00048828125 |
| 8 | 256 | 0.0078125 |
| 6 | 64 | 0.03125 |
| 4 | 16 | 0.125 |
| 2 | 4 | 0.5 |

The maximum bit-depth setting still
performs quantization.

It is not equivalent to transparent
floating-point passthrough.

No dithering is currently implemented.

## 6. Sample-and-Hold Processing

Supported hold length:

- Minimum: 1 frame
- Maximum: 256 frames
- Default: 1 frame

The engine captures a new quantized
stereo sample pair at the beginning
of each hold interval.

Captured values remain unchanged
for the configured number of frames.

Left and right channels share capture
timing but maintain independent values.

Hold state persists across audio
processing block boundaries.

Effective sample rate:

    effective_rate = sample_rate / hold_length

At a nominal sample rate of 48000 Hz:

| Hold length | Effective sample rate |
|-------------|-----------------------|
| 1 | 48000 Hz |
| 2 | 24000 Hz |
| 4 | 12000 Hz |
| 8 | 6000 Hz |
| 12 | 4000 Hz |
| 16 | 3000 Hz |
| 24 | 2000 Hz |
| 32 | 1500 Hz |
| 48 | 1000 Hz |
| 64 | 750 Hz |
| 128 | 375 Hz |
| 256 | 187.5 Hz |

No anti-aliasing filter is applied.

Aliasing and spectral images are
intentional characteristics of the engine.

## 7. Wet/Dry Mixing

The SignalProcessor implements linear
wet/dry mixing.

    output = dry * (1 - mix) + wet * mix

Supported mix range:

- Minimum: 0.0
- Maximum: 1.0
- Default: 1.0

At zero wet mix, the original input
is preserved exactly.

The selected engine continues advancing
its internal state during zero wet mix.

At full wet mix, the processed engine
output is returned directly.

Invalid nonfinite mix parameters
fall back to zero wet mix.

Nonfinite dry samples are sanitized
during partial wet/dry mixing.

The exact dry path intentionally
preserves the original input values.

## 8. Bypass and Engine State

The SignalProcessor initializes with:

- Engine: None
- Bypass: Disabled
- Mix: 1.0
- CRUSH bit depth: 16
- CRUSH hold length: 1

Engine None provides transparent
digital passthrough.

Enabled bypass also provides transparent
digital passthrough.

Changing engine selection or bypass state
resets the CRUSH capture state.

Changing CRUSH bit depth or hold length
resets the capture state.

Reapplying an unchanged parameter does
not unnecessarily reset capture state.

Explicit reset clears held samples and
capture timing while preserving configured
engine parameters.

Bypass is implemented in software.

No physical analog bypass circuit
has been implemented or validated.

## 9. Proposed Physical Controls

| Control | Proposed function |
|---------|-------------------|
| PARAM A | Bit depth |
| PARAM B | Hold length |
| RATE | Reserved |
| MIX | Wet/dry balance |
| CRUSH | Engine selection |
| BYPASS | Digital bypass |
| MUTATE | Future parameter mutation |

Physical controls are not yet implemented.

Final potentiometer response curves
remain subject to hardware auditioning.

Nonlinear parameter mapping may provide
more useful control over aggressive
degradation settings.

Parameter smoothing and transition
click suppression remain future work.

## 10. Desktop Renderer

Build the native application from
the repository root:

    cmake --build build/native --parallel

Display available options:

    ./build/native/corrupt-render --help

Supported options:

| Option | Accepted values |
|--------|-----------------|
| --engine | none or crush |
| --bits | 2 through 16 |
| --hold | 1 through 256 |
| --mix | 0.0 through 1.0 |
| --bypass | Flag |
| --help | Flag |

Example:

    ./build/native/corrupt-render \
        --engine crush \
        --bits 4 \
        --hold 24 \
        --mix 1.0 \
        input.wav \
        output.wav

Input requirements:

- Stereo WAV
- 48000 Hz sample rate

Output format:

- Stereo WAV
- 32-bit floating-point samples
- 48000 Hz sample rate

The renderer refuses to overwrite
an existing output file.

## 11. Initial Auditioning Presets

These configurations are engineering
auditioning presets.

They are not implemented firmware
preset slots.

| Preset | Bits | Hold | Mix |
|--------|------|------|-----|
| SAMPLER | 12 | 2 | 1.00 |
| RUST | 8 | 4 | 0.75 |
| INDUSTRIAL | 6 | 12 | 1.00 |
| SYSTEM ROT | 4 | 24 | 1.00 |
| TOTAL CORRUPTION | 2 | 64 | 1.00 |

Subjective evaluation using the generated
170 BPM breakbeat:

| Preset | Rating |
|--------|--------|
| SAMPLER | 2/5 |
| RUST | 2/5 |
| INDUSTRIAL | 4/5 |
| SYSTEM ROT | 5/5 |
| TOTAL CORRUPTION | 4/5 |

More aggressive configurations received
higher subjective ratings.

SYSTEM ROT produced characteristics
reminiscent of vintage handheld
video game audio.

TOTAL CORRUPTION produced pronounced
rhythmic fragmentation.

These ratings represent an individual
engineering listening session rather
than a controlled listening study.

## 12. Real-World Audio Experiments

Additional auditioning was performed
using a vinyl-derived drum break
identified as NANA.

The original recording was converted
from stereo 44100 Hz PCM audio to
stereo 48000 Hz floating-point WAV.

Converted reference:

- Frames: 301558
- Duration: 6.282458 seconds
- Peak: approximately -0.32 dBFS
- Combined RMS: approximately -13.48 dBFS

Initial CRUSH configurations produced
less pronounced subjective degradation
than the generated breakbeat.

Additional experiments evaluated:

- Input attenuation
- Post-processing makeup gain
- Isolated bit-depth reduction
- Isolated sample-rate degradation
- Extended sample hold lengths

Input attenuation increased the perceived
degradation during initial listening.

Compensated output renders did not
produce the desired subjective improvement.

Automatic makeup gain and the proposed
SIGNAL STARVE control were deferred.

Extended sample-and-hold experiments
produced scratchy digital artifacts
and noticeable tonal changes.

The maximum hold length was therefore
increased from 64 to 256 frames.

## 13. Extended Hold Validation

Six experimental configurations were
implemented in Python and subsequently
rendered using the native C++ engine.

| Bits | Hold | Effective rate | Result |
|------|------|----------------|--------|
| 4 | 64 | 750 Hz | PASS |
| 4 | 128 | 375 Hz | PASS |
| 4 | 256 | 187.5 Hz | PASS |
| 8 | 64 | 750 Hz | PASS |
| 8 | 128 | 375 Hz | PASS |
| 8 | 256 | 187.5 Hz | PASS |

Each comparison verified 603116
individual audio samples.

Total samples compared: 3618696.

Maximum absolute error: 0.0.

RMS error: 0.0.

All six configurations passed exact
numerical sample equality.

This establishes equivalence between
the tested Python prototype and
native C++ implementation.

It does not establish byte-identical
WAV container contents or embedded
execution equivalence.

## 14. Tonal Characteristics

Measured dominant frequencies for
the 4-bit NANA renders:

| Hold | Left | Right |
|------|------|-------|
| 64 | 89.46 Hz | 89.46 Hz |
| 128 | 76.40 Hz | 76.40 Hz |
| 256 | 49.98 Hz | 22.76 Hz |

The observed changes are consistent
with the intentional sample-rate
degradation and aliasing behavior.

Dominant frequency measurements do
not necessarily represent perceived
musical pitch.

Some 4-bit renders reached negative
digital full scale.

The 8-bit extended renders reached
approximately -0.35 dBFS.

Physical codec headroom and analog
output clipping remain unverified.

## 15. Automated Verification

### Native DSP Assertions

| Test suite | Passed |
|------------|--------|
| CRUSH quantization | 44/44 |
| CRUSH sample-and-hold | 23/23 |
| SignalProcessor integration | 46/46 |
| Total | 113/113 |

Verified behavior includes:

- Parameter initialization
- Parameter boundary handling
- Quantization level accuracy
- Quantization rounding
- Saturation
- Nonfinite input handling
- Stereo isolation
- Sample-and-hold timing
- Block boundary independence
- State persistence
- State reset behavior
- In-place processing
- Wet/dry mixing
- Digital bypass
- Engine selection
- Reinitialization

All 256 supported hold lengths
were exercised by timing and
block independence tests.

### CLI Validation

Fourteen invalid argument cases
were correctly rejected.

Coverage included:

- Invalid hold lengths
- Invalid bit depths
- Invalid mix values
- Nonfinite mix values
- Invalid engine selection
- Missing parameter values
- Unknown options

All fourteen cases returned
exit status 1 with the expected
argument-specific diagnostic.

### Desktop Regression

All six generated reference audio
signals passed exact passthrough
regression testing.

Samples verified: 3964236.

Maximum absolute error: 0.0.

RMS error: 0.0.

Final recorded regression duration:

13.772 seconds.

### Transparency Verification

Test configuration:

- Engine: CRUSH
- Bit depth: 2
- Hold length: 256

Both enabled bypass and zero wet
mix produced exact numerical
equality with the original NANA
reference recording.

| Test | Samples | Result |
|------|---------|--------|
| Bypass | 603116 | PASS |
| Zero wet mix | 603116 | PASS |
| Total | 1206232 | PASS |

Maximum absolute error: 0.0.

RMS error: 0.0.

### Validation Summary

| Validation category | Result |
|---------------------|--------|
| DSP assertions | 113/113 |
| Invalid CLI arguments | 14/14 |
| Desktop regression | 6/6 |
| Python/C++ equivalence | 6/6 |
| Transparency tests | 2/2 |

Total exact audio sample comparisons
across the final validation groups:

8789164.

This count includes repeated comparisons
of source material under different
processing configurations.

Detected numerical discrepancies: 0.

## 16. Embedded Compilation

Target:

- STM32H750
- ARM Cortex-M7
- Hardware floating-point ABI
- ARM GCC 16.2.0
- libDaisy v9.0.0

Clean embedded build exit status: 0.

Verified generation of:

- CORRUPT_01.bin
- CORRUPT_01.elf
- CORRUPT_01.hex
- CORRUPT_01.map

Verified linked CRUSH and
SignalProcessor processing symbols.

All nine observed compiler and
linker warnings matched the
previously documented baseline.

No new warning categories were
introduced.

### Embedded Memory Utilization

| Resource | Previous | CRUSH |
|----------|----------|-------|
| FLASH | 73860 B | 74684 B |
| SRAM | 12520 B | 12568 B |
| ELF text | 72252 B | 73076 B |
| ELF data | 1608 B | 1608 B |
| ELF BSS | 28012 B | 28060 B |
| RAM_D2 | 16 KiB | 16 KiB |

Additional internal flash usage:

824 bytes.

Additional SRAM usage:

48 bytes.

Internal flash utilization:

56.98 percent.

Remaining internal flash:

56388 bytes.

External SDRAM and QSPI flash
remain unused.

Linker garbage collection removes
currently unused functions.

These measurements do not represent
the final resource requirements of
a fully controlled CRUSH instrument.

### Firmware Artifact Checksum

Observed ELF SHA-256:

6446420bc7a52f9b94240d4e14d651a0f2bda9a43b2fb0b5f7329af2035737df

The checksum identifies the observed
development build.

Reproducible firmware generation
has not yet been established.

## 17. Desktop Rendering Performance

The six extended native renders
processed the 6.282458-second
NANA recording in approximately
0.033 to 0.035 seconds each.

Observed realtime factors:

| Bits | Hold | Realtime factor |
|------|------|-----------------|
| 4 | 64 | 188.25x |
| 4 | 128 | 185.52x |
| 4 | 256 | 181.17x |
| 8 | 64 | 183.68x |
| 8 | 128 | 189.80x |
| 8 | 256 | 183.66x |

These measurements include desktop
file processing overhead.

They are not embedded CPU benchmarks
or audio callback timing measurements.

## 18. Known Limitations

The current development baseline
does not implement or establish:

- Physical hardware execution
- Embedded realtime performance
- Analog input/output calibration
- Physical audio latency
- Physical effect selection
- Potentiometer parameter mapping
- Parameter smoothing
- Click-free state transitions
- Concurrent parameter update safety
- Hardware analog bypass
- Dithering
- Anti-alias filtering
- Automatic makeup gain
- SIGNAL STARVE
- MUTATE integration
- MIDI synchronization
- Persistent preset storage

The firmware currently initializes
with no active processing engine.

Physical hardware validation remains
dependent on Daisy Seed3 availability.

## 19. Release Acceptance

CRUSH_001 has satisfied the desktop
DSP development acceptance criteria
and embedded compilation requirements.

The engine is suitable for inclusion
in the v0.0.4-dev pre-hardware
development baseline.

This acceptance does not constitute
production firmware approval or
physical hardware certification.

Further development will proceed
through hardware bring-up, audio
validation, physical control
integration and additional signal
destruction engines.
