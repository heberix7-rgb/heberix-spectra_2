# HEBERIX SPECTRA v0.2 - early prototype

A first JUCE/C++17 Windows VST3 candidate. **Not yet a finished SPAN-class analyzer.**

## Build
On Windows with Visual Studio 2022 C++ workload and CMake >=3.22:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

JUCE 8.0.10 is fetched during CMake configure, or set `-DJUCE_DIR_LOCAL=...`.
GitHub Actions builds on pushes to main and publishes a VST3 artifact if successful.

## Current functionality
- Transparent audio passthrough; mono/stereo float and double callbacks.
- 4096-bin-size Hann FFT view (4096 samples, 2049 frequency bins), 30 Hz visual refresh.
- Current spectrum with fast attack and configurable dB/s decay; independent decaying peak trace.
- HOLD freeze/release, peak visibility, reset, basic RMS L/R and block correlation, dark theme.
- Sample-rate-aware logarithmic display, 20 Hz to 20 kHz (frequencies above Nyquist clamped to final bin).

## Known limitations / honest test status
- Full JUCE VST3 compilation and DAW loading have NOT been run in this environment. GitHub Actions is the first build check.
- No True Peak, LUFS, routing, A/B, user presets, underlay, stereo spectral overlay, frequency zoom or advanced FFT modes yet.
- The UI is an original approximation of the design, not pixel-perfect. It is fixed-size.
- RMS and correlation are per host block, not time-windowed professional meters.
- The FFT queue drops new samples when full. The UI reads up to 4096 samples per refresh; at high sample rates the analysis will skip audio and does not implement precise overlap timing.
- With no new samples, FFT reuses its last window until the host feeds silence; stopping the transport may therefore leave the trace visible.
- No automation of visual settings and no persistence of visual settings in this iteration.

## Manual DAW checklist
1. Insert on mono/stereo audio track, verify audio is unchanged by bypass comparison.
2. Play a 1 kHz tone, inspect spectrum peak.
3. Stop audio, inspect decay behavior; report if the host stops callbacks.
4. Test HOLD, PEAK HOLD, RESET, FAST/MEDIUM/SLOW.
5. Report screenshots and GitHub Actions logs for failed builds.
