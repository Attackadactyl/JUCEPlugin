# Example FX — JUCE Audio Plugin

A feature-rich JUCE audio plugin with distortion, filtering, and delay.

## Signal Chain

```
Input → Gain → Distortion (+ Tone) → Low-Pass Filter → Delay → Dry/Wet Mix → Output
```

## Parameters

### Gain
| Parameter | Range           | Description         |
|-----------|-----------------|---------------------|
| Gain      | -60 dB → +12 dB | Input level control |

### Distortion
| Parameter  | Range                                              | Description                                        |
|------------|----------------------------------------------------|----------------------------------------------------|
| Drive      | 0 → 1                                              | Distortion intensity (maps to 1x–20x input gain)  |
| Type       | Soft Clip / Hard Clip / Asymmetric / Wavefold / Bitcrush | Waveshaping algorithm                        |
| Bias       | -1 → +1                                            | DC offset before clipping (adds even harmonics)   |
| Tone       | 200 Hz → 20 kHz                                    | Post-distortion brightness (one-pole LPF)         |
| Oversample | Off / 2x / 4x                                      | Reduces aliasing at high drive levels              |

### Filter
| Parameter    | Range           | Description                    |
|--------------|-----------------|--------------------------------|
| Filter Cutoff| 20 Hz → 20 kHz  | Biquad IIR low-pass filter     |

### Delay
| Parameter  | Range          | Description                              |
|------------|----------------|------------------------------------------|
| Delay Time | 1 ms → 1000 ms | Echo time                                |
| Feedback   | 0 → 0.95       | How many echoes repeat (capped for safety)|
| Delay Mix  | 0 → 1          | Blend between dry and delayed signal     |

### Output
| Parameter | Range | Description                |
|-----------|-------|----------------------------|
| Mix       | 0 → 1 | Global dry/wet blend       |

## Distortion Types

- **Soft Clip** — `tanh` waveshaper. Smooth, warm saturation resembling tube overdrive.
- **Hard Clip** — Flat ceiling at ±1. Harsh, aggressive, digital character.
- **Asymmetric** — Clips positive and negative peaks differently, producing even harmonics for a more analog feel.
- **Wavefold** — Folds the waveform back on itself using a sine function, creating dense metallic harmonics.
- **Bitcrush** — Quantizes the signal to fewer bits. More drive = fewer bits = crunchier lo-fi texture.

## Oversampling

Distortion creates harmonics that can exceed the Nyquist frequency and alias back as inharmonic artifacts. The oversample control processes the distortion stage at 2x or 4x the native sample rate, then downsamples — keeping the tone clean at high drive settings. Trade-off is CPU cost.

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Plugin binaries:
- `build/ExampleFX_artefacts/Release/VST3/`
- `build/ExampleFX_artefacts/Release/AU/` (macOS only)
- `build/ExampleFX_artefacts/Release/Standalone/`

### Requirements

- CMake ≥ 3.22
- C++17 compiler (Clang, GCC, MSVC)
- **macOS**: Xcode command-line tools
- **Windows**: Visual Studio 2022 (or Build Tools) with "Desktop development with C++"
- **Linux**: `sudo apt install libasound2-dev libcurl4-openssl-dev libfreetype6-dev
  libx11-dev libxcomposite-dev libxcursor-dev libxrandr-dev libxinerama-dev
  mesa-common-dev`

### Testing Without a DAW

The Standalone build creates an `.exe` / `.app` you can run directly. Use
Options → Audio Settings to select your audio device.
