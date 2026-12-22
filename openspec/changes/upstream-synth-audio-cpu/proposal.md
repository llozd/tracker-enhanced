# Upstream synth plugins and audio CPU

**Status: planned**

**Platforms:** the synth plugin system is Plus and Mini only (`FEATURE_SYNTH`). The audio CPU work in `core/libs/Audio` applies to all three devices.

## Why
Polyend Tracker CE 1.1.0 lowered audio CPU by about 30% on Plus and Mini and 36% on the Original, and made the stock synth engines (ACD, FAT, VAP, WTFM, PERC, DIRT, CHIP) 1.5 to 3.3 times faster while voices play. We took its output latency fix (`tighter-output`) and display rewrite (`display-lists`), but the rest is tied to its new synth system:

- The closed-source `synth/lib/libPolySynth.a` is gone. The synth library is open source (`synth/source/`), and every engine is a `.psyn` plugin loaded from `/System/Synths/` on the SD card.
- The stock engine speedups exist only as rebuilt `.psyn` plugins (`1620e85`) and changes to the synth library source.
- The audio CPU commits (`7482cc8`, `0238786`) mix `core/libs/Audio` changes (faster DSP, sleeping idle voices, tracks and master effects, skipping silent parts of the graph, IMX `fastmem`) with changes to the synth library and the plugin loader.

## What changes
1. Move to upstream's open-source synth library and the `.psyn` plugin loader, replacing `libPolySynth.a`.
2. Port MONO, GRIT, PHASE and POLY from built-in `CustomSynthVoice` engines (`core/synth/engines/`) to `.psyn` plugins, keeping their `InstrumentTypeId` values so projects and `.patch` files still load.
3. Take the stock `.psyn` engines with their speedups, and per-patch `Voice Sleep` and `tickIdle()`.
4. Port the `core/libs/Audio` parts of `7482cc8` and `0238786`, reconciled with our inserts, buses and the existing "skip silenced mixer inputs" change.
5. Decide what to do with upstream's overlapping features: PHZ against our PHASE, upstream's patch randomiser against `synth-randomise`, OXIDE and the shared `SamplePool`.

## Open questions
- **SD layout:** the plugins live under `/System/`, which also moves `Effects/`, `Themes/` and `Patches/`. Take the whole `/System/` layout, or only the parts the plugins need?
- **Memory:** upstream reserves `PSYN_RAM_POOL_SIZE` (6 MB) of external RAM on IMX. How much sample memory does that cost us, on top of 512-row patterns and the display lists?
- **Original:** which audio CPU changes fit within its 86% flash and 97% external RAM?
- **Engines:** keep PHASE, take PHZ, or both?
- **Order:** port the audio CPU work first, without the synth parts, or move to the plugin system first so it can be taken whole?
