# Upstream synth plugins and audio CPU

**Status: planned**

**Platforms:** the synth plugin system is Plus and Mini only (`FEATURE_SYNTH`). The audio CPU work in `core/libs/Audio` applies to all three devices.

## Why
Polyend Tracker CE 1.1.0 lowered audio CPU by about 30% on Plus and Mini and 36% on the Original, and made the stock synth engines (ACD, FAT, VAP, WTFM, PERC, DIRT, CHIP) 1.5 to 3.3 times faster while voices play. We took its output latency fix (`tighter-output`) and display rewrite (`display-lists`), but the rest is tied to its new synth system:

- The closed-source `synth/lib/libPolySynth.a` is gone. The synth library is open source (`synth/source/`), and every engine is a `.psyn` plugin loaded from `/System/Synths/` on the SD card.
- The stock engine speedups exist only as rebuilt `.psyn` plugins (`1620e85`) and changes to the synth library source.
- The audio CPU commits (`7482cc8`, `0238786`) mix `core/libs/Audio` changes (faster DSP, sleeping idle voices, tracks and master effects, skipping silent parts of the graph, IMX `fastmem`) with changes to the synth library and the plugin loader.

## Approach: replace our synth layer with upstream's, then rebuild our engines as plugins
Rather than merging upstream's synth system into ours, remove our synth layer and take upstream's whole, then port our engines to it. Upstream's C++ plugin path uses the same `sdk::CustomSynthVoice<Voice, ParamId>` base class as our engines: its CHIP plugin (`synth-plugin-sdk/engines/chip.cpp`) is our `ChiptuneSynthVoice` plus a `randomizePatch()` and `PSYN_REGISTER_CPP_VOICE(...)`. Our engines port the same way, with their DSP code unchanged.

**Removed:** `libPolySynth.a`, the built-in engine registry (`core/synth/registry.cpp`), `Synth::kSynthTypes` and the model and badge tables, the patch-type check in `Synth::isPatchForPart`, and `synth-randomise`.

**Taken from upstream:** the synth library source, the `.psyn` loader and plugin pool, the stock engines as plugins (with their speedups, `Voice Sleep` and `tickIdle()`), PHZ, OXIDE, the patch randomiser, the `/System/` SD layout, and the audio CPU commits as they are.

**Rebuilt as plugins:** MONO, GRIT and POLY (and PHASE, see the open questions), each with a `randomizePatch()` carrying our "always playable" rules from `synth-randomise` (short attacks, a safe sustain, open cutoff).

## Decisions
- **New engine IDs.** Upstream uses `InstrumentTypeId` 9 to 12 (Modal, PD/PHZ, Granular, Sample), which clash with ours (10 MONO, 11 GRIT, 13 PHASE, 14 POLY). Our plugins get fixed IDs in a block well above upstream's (for example from 32), so future upstream engines do not clash again. `.patch` files store the ID, so this needs a migration (below).
- **One randomiser:** upstream's engine-owned `randomizePatch()`, on upstream's control (Shift in the Synth Patch Editor). Our one-level **Previous** undo is dropped unless re-added on top.

## Migration
- **Projects:** a project version step remaps each synth part's model from our index to the new engine list. A part on an engine that no longer exists starts from its defaults, as in project version 21.
- **`.patch` files:** factory patches are regenerated for the new IDs. User patches in our engines' folders have their ID rewritten once, on boot or on load, by folder (a MONO folder patch with ID 10 becomes MONO's new ID, not PHZ).
- **SD card:** `Patches/`, `Effects/` and `Themes/` move under `/System/`, with the release zip and docs to match.

## Risks
- **Inserts and buses:** our insert slots and bus outputs are attached to the synth parts in the files upstream rewrote (`synth_PolySynth`, `Synth.cpp`, `SynthEditor`, `mtAudioEngine`). They have to be re-attached to upstream's versions. This is the bulk of the work.
- **Memory:** the plugin pool takes 6 MB of `EXTERNAL_RAM` on IMX against about 2.5 MB of headroom, so sample memory shrinks by about 3.5 MB or more, on top of 512-row patterns and the display lists.
- **Original:** no synths, but the audio CPU commits must still fit its 86% flash and 97% external RAM.

## Open questions
- **PHZ and PHASE** are both phase distortion. Drop PHASE (one less port and migration) or keep both?
- **Previous:** re-add one-level undo to upstream's randomiser, or drop it?
- **Plugin pool size:** keep upstream's 6 MB, or smaller to save sample memory?
