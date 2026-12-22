# Tighter audio output

**Status: implemented**, untested on hardware

**Platforms:** all. A change to the order the output objects update in, so no feature gate.

## Why
Audio leaves the Tracker one block (128 samples, about 2.9 ms) later than it needs to. Polyend Tracker CE 1.1.0 fixed this upstream (`a431324`, "reorder AudioOutput to remove ~2.9 ms output latency").

## Findings
The audio library updates objects in the order they are constructed (`AudioStream::update_all` walks `first_update` in construction order). In `core/AudioEngine/AudioOutput.h` the `AudioOutputStream` (and on IMX the `UsbOutputStream`) is declared before the final mixers it reads from, so each block it sends the mix of the block before.

## What changes
Declare the output stream and the USB output after the final mixers. The chain (sidechain mux, master insert, limiters, final mixers, outputs) then updates in signal order and the outputs send the current block. The upstream diff does not apply as is (our `AudioOutput` has the master insert, and no USB output on the Original), so the order is ported by hand.
