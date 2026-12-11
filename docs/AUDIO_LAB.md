# CORRUPT_01 Audio Engineering Laboratory

## Laboratory Information

- Project: CORRUPT_01
- Project baseline: v0.0.3-dev
- Hardware revision: REV_00
- Firmware version: 0.0.1-dev
- Development host: reb00t
- Operating system: Garuda Linux
- Established: 2026-12-10

## Purpose

The audio engineering laboratory provides an
environment for developing, auditioning, comparing
and validating CORRUPT_01 signal processing engines.

The laboratory complements the automated native
DSP regression suite with subjective listening,
visual inspection and audio routing capabilities.

Physical hardware testing will be introduced
following acquisition of the Daisy Seed3 platform.

## Application Inventory

| Application | Verified package version | Purpose |
|-------------|--------------------------|---------|
| Ardour | 9.11-1 | Audio engineering sessions |
| Audacity | 1:3.7.9-1 | Waveform inspection and editing |
| Carla | 2.5.10-4 | Audio plugin hosting |
| PlugData | 0.9.3_2-4 | Experimental DSP prototyping |
| qpwgraph | 1.0.5-1 | PipeWire audio routing |
| ALSA utilities | 1.2.16-1 | Audio device diagnostics |
| PipeWire | 1:1.6.12-1 | Audio server |
| PipeWire JACK | 1:1.6.12-1 | JACK compatibility |
| WirePlumber | 0.5.21-1 | Audio session management |

These applications are workstation engineering
tools rather than embedded firmware dependencies.

PlugData prototypes do not replace the portable
C++ DSP implementation.

## Installation

### Arch Linux / Garuda Linux

Install repository packages:

```bash
sudo pacman -S --needed \
    ardour \
    audacity \
    carla \
    qpwgraph \
    alsa-utils \
    pipewire \
    pipewire-jack \
    wireplumber
```

PlugData was installed using the AUR package:

```bash
paru -S plugdata-bin
```

Review AUR package definitions before installation.

Package versions may change following workstation
updates.

## Audio Server Configuration

The workstation uses PipeWire with JACK
compatibility and WirePlumber session management.

A separate JACK daemon is not required.

### Verified Clock Configuration

| Setting | Value |
|---------|-------|
| Clock rate | 48000 Hz |
| Allowed rates | 48000 Hz |
| Default quantum | 1024 frames |
| Minimum quantum | 32 frames |
| Maximum quantum | 2048 frames |
| Forced quantum | 0 |
| Forced rate | 0 |

An active audio graph operating at 512 frames
and 48000 Hz was observed during verification.

Nominal processing intervals:

| Frames | Duration at 48 kHz |
|--------|-------------------|
| 128 | 2.67 ms |
| 256 | 5.33 ms |
| 512 | 10.67 ms |
| 1024 | 21.33 ms |
| 2048 | 42.67 ms |

These intervals do not establish physical
round-trip audio latency.

No persistent forced quantum or sample rate
was required for the verified configuration.

## Audio Hardware

### PreSonus StudioLive AR22USB

Detected and verified as a USB audio device.

Observed operating configuration:

- USB high-speed connection
- PipeWire Pro Audio profile
- 22 capture channels
- 4 playback channels
- 48000 Hz active sample rate
- 24-bit capture samples
- 24-bit playback samples in 32-bit containers

Supported sample rates reported by the device:

- 44100 Hz
- 48000 Hz
- 88200 Hz
- 96000 Hz

Both USB playback and capture streams were
observed running at approximately 48000 Hz.

Physical channel mapping, analog gain calibration
and external hardware loopback measurements
remain pending.

### Logitech G733

Used as the initial stereo monitoring device.

Verified stereo playback through PipeWire.

The headset microphone is not required for
desktop DSP auditioning.

No direct microphone connection to either
engineering playback track was present in the
final verified routing configuration.

## Ardour Engineering Session

Session name:

CORRUPT_01_LAB

Session location:

```text
~/Projects/corrupt-audio-lab/CORRUPT_01_LAB/
```

Session file:

```text
CORRUPT_01_LAB.ardour
```

Observed session directory size: 26 MB.

The session is maintained outside the primary
CORRUPT_01 source repository.

### Session Configuration

| Parameter | Value |
|-----------|-------|
| Audio backend | JACK/PipeWire |
| Sample rate | 48000 Hz |
| Tempo | 170 BPM |
| Time signature | 4/4 |
| Master channels | Stereo |
| Reference track | 01_REFERENCE |
| Software track | 02_SOFTWARE |
| Track gain | 0 dB |
| Master gain | 0 dB |
| Track monitoring | Disk |

Both tracks use stereo audio regions beginning
at the session start.

No intentional signal processing plugins are
inserted into the reference or software tracks.

### Session Audio Sources

Reference:

```text
laboratory/test_signals/generated/06_breakbeat_170bpm.wav
```

Software processed:

```text
laboratory/recordings/06_breakbeat_passthrough.wav
```

Both files contain stereo 48000 Hz floating-point
audio with a duration of 11.294125 seconds.

The files are copied into the Ardour session
during import.

## Audio Routing

The verified desktop auditioning configuration
uses the following signal path:

```text
01_REFERENCE L/R ----+
                     |
                     +--> Master L/R
                     |         |
02_SOFTWARE L/R -----+         |
                               v
                     Logitech G733 L/R
```

The reference and software tracks do not require
physical audio capture inputs.

Ardour physical input monitoring utility ports
may remain visible in the PipeWire graph.

These utility connections are distinct from
direct connections to audio track inputs.

Do not connect physical capture inputs to the
engineering playback tracks unless required
for a specific test.

## A/B Auditioning Procedure

1. Open CORRUPT_01_LAB in Ardour.
2. Confirm the JACK/PipeWire backend is connected.
3. Confirm the session sample rate is 48000 Hz.
4. Confirm both audio regions begin at session start.
5. Confirm both track gains are equal.
6. Confirm normal polarity on both stereo tracks.
7. Solo 01_REFERENCE and audition the reference.
8. Disable its solo state.
9. Solo 02_SOFTWARE and audition the processed audio.
10. Compare audible differences.
11. Stop playback and restore the desired solo state.

Use conservative headphone and speaker levels.

Do not play identical reference and processed
tracks simultaneously during normal A/B auditioning.

Summing identical signals increases their
amplitude by approximately 6.02 dB.

## Stereo Null Test Procedure

The null test compares the difference between
two aligned stereo signals.

1. Confirm both tracks begin at the same sample.
2. Confirm equal gain and stereo panning.
3. Disable track solo and mute states.
4. Disable any signal processing plugins.
5. Invert both channel polarities on 02_SOFTWARE.
6. Play both tracks simultaneously.
7. Observe the master output and residual signal.
8. Stop playback.
9. Restore normal polarity on both channels.
10. Save the session.

Expected result for identical passthrough audio:

- Both source tracks contain active audio.
- Both source tracks exhibit matching levels.
- The master output cancels to silence.

The desktop regression suite provides the
authoritative exact sample comparison.

Ardour null testing is a complementary
verification of session alignment and routing.

A numerical DAW residual measurement has
not been recorded for this baseline.

## Verified Desktop Passthrough

Automated regression results established
during M00.6:

- Reference signals tested: 6
- Samples compared per run: 3964236
- Maximum absolute error: 0.0
- RMS error: 0.0
- Exact sample equality: PASS

During M00.7, reference and processed audio
were imported into Ardour and auditioned
successfully.

The stereo polarity controls were exercised
and subsequently restored to normal polarity.

The session was saved following verification.

## Diagnostic Commands

### Audio Device Status

```bash
wpctl status
```

### Audio Graph Connections

```bash
pw-link -l
```

### Audio Graph Performance

```bash
pw-top
```

### PipeWire Clock Settings

```bash
pw-metadata -n settings
```

### ALSA Playback Devices

```bash
aplay -l
```

### ALSA Capture Devices

```bash
arecord -l
```

### Audio Routing Interface

```bash
qpwgraph
```

### Launch Ardour

```bash
pw-jack ardour9
```

### Audio Service Verification

```bash
systemctl --user is-active \
    pipewire \
    pipewire-pulse \
    wireplumber
```

## Session Baseline

Observed SHA-256 checksum of the saved
Ardour session file:

```text
dacb8eabe73696d8e1c46061e02658e952da4e46dc35f3de2bdebc73d8ff7072
```

Recorded: 2026-12-10

This checksum identifies the observed session
file at milestone verification.

It is not a checksum of the complete session
directory and may change during normal use.

The session directory is not currently included
in the CORRUPT_01 Git repository.

Independent session backup remains recommended.

## Future Laboratory Development

Planned additions:

- CRUSH engine auditioning
- OVERLOAD engine auditioning
- STUTTER engine auditioning
- SHRED engine auditioning
- Parameter boundary testing
- Wet/dry comparison
- Embedded hardware loopback
- Analog gain calibration
- Audio interface channel mapping
- Noise floor measurements
- Frequency response measurements
- Physical latency measurements
- MIDI synchronization testing
- Long-duration stability testing

REW installation and calibrated measurement
procedures are deferred until physical
hardware testing is required.

## Validation Limitations

The desktop laboratory does not establish:

- Daisy Seed3 firmware execution
- Embedded real-time DSP performance
- Analog audio fidelity
- Physical round-trip latency
- Calibrated distortion measurements
- Physical input and output voltage compatibility

These requirements will be addressed during
subsequent hardware development milestones.

---

CORRUPT_01 // REV_00
