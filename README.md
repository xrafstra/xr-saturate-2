# XR Saturate

Windows VST3 multiband saturator starter project built with JUCE and CMake.

## Build

1. Install Visual Studio 2022 with **Desktop development with C++**, CMake, and Git.
2. Run PowerShell:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\setup.ps1
.\build.ps1
```

The first CMake configure downloads JUCE 8.0.4. The VST3 is written to `build/XRSaturate_artefacts/Release/VST3`.

## Controls

- Click in the spectrum to add crossovers; drag crossover handles without crossing neighbors.
- Drive supports 0–100% and the corner style button switches Tape/Tube.
- Oversampling: Off, 2x, 4x, 8x; 4x is the default. The UI reports the processor's oversampling latency.
- Current DSP is a compact low-latency prototype using distinct tape/tube waveshaping. The supplied Plugin Doctor files are preserved as reference material externally; the next calibration pass can fit their measured curves into the shapers.

## Measurement data

The attached data appears to be frequency-response / analysis output rather than a complete static transfer-function sweep for both modes. To reproduce Saturn curves more closely, provide matching Tape drive files and, ideally, oscilloscope or Hammerstein data captured with a stepped input level at each drive value. The current project remains buildable without importing those files.
