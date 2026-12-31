# Spectacle

A WCLAP port of [Spectacle](https://github.com/jpcima/spectacle) 2.0 by Jean Pierre Cimalando (ISC). It is not an official build. It is
based on the original's newest commit, nine after the release 2.0.

Build: `git submodule update --init dpf`, in `dpf` the same for `dgl/src/pugl-upstream`, then `scripts/build-port.sh ../spectacle` in
`circuit-forge`.

It shows the sound's spectrum and lets the sound through unchanged.

## What works

Tried by script in the kit's test page, in Chromium and Firefox at 100 % and WebKit at 200 %: the spectrum of a sine, all settings, freezing, reading
values at the cursor and the nearest peak, zooming and its reset, hiding the bar, moving the windows, the handle in the corner. Loading a session with the
editor open, and after reopening. Changing settings with the audio stopped by the host.

The analysis was compared with the original's, both built natively, in 216 combinations of algorithm, resolution and step: 209 are within
0.05 dB above -70 dB. Between -70 and -100 dB a few bins differ by up to 1.5 dB. The other seven combinations are those that the original gets
wrong, see `MultirateSTFT.cpp` below.

## What doesn't

- **Themes**: only the default one. The original reads others from files on the disk, a web page has none there.
- At 200 % scaling the page draws at 100 % and is enlarged, so its text is a little soft.
- **Load**: a resolution of 16384 with a step of 64 and `STFT x5` to `x8` needs 108 to 156 % of real time (V8, 48 kHz), so the sound breaks up. High
  resolutions with small steps need much computing time in the original, too.

Not tested: the page in a native host, touch.

## What was changed

- `dpf` is a newer DPF (d4c2ce6), because the old one can't draw with WebGL. The widgets are adapted to it.
- KISS FFT in place of FFTW, whose licence is the GPL. `kissfft/fftw3.h` has the few functions of FFTW that the plugin calls.
- The editor reads the plugin's memory in the original. Here the two are separate modules: `module.cpp` sends the spectrum to the page.
- `PluginSpectralAnalyzer`: new settings are prepared in the host's main thread, not in a thread of its own. The buffers for the editor are larger:
  at a resolution of 8192 the original wrote past their end.
- `MultirateSTFT.cpp`: with `STFT x8` and a step of 64 the lowest band never changed.
- `SpectrumView.cpp`: draws nothing before the first spectrum has come; the original read outside of its data.

New are this folder, the workflow, and a line in the README. The original's workflow is gone.
