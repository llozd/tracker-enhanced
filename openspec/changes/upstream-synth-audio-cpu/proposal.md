# Upstream synth plugins and audio CPU

**Status: implemented**, untested on hardware. Audio CPU before and after to be measured.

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

**Rebuilt as plugins:** MONO, GRIT and POLY, each with a `randomizePatch()` carrying our "always playable" rules from `synth-randomise` (short attacks, a safe sustain, open cutoff).

## Decisions
- **New engine IDs.** Upstream uses `InstrumentTypeId` 9 to 12 (Modal, PD/PHZ, Granular, Sample), which clash with ours (10 MONO, 11 GRIT, 13 PHASE, 14 POLY). Our plugins get fixed IDs in a block well above upstream's (for example from 32), so future upstream engines do not clash again. `.patch` files store the ID, so this needs a migration (below).
- **One randomiser:** upstream's engine-owned `randomizePatch()`, on upstream's control (Shift in the Synth Patch Editor). Our one-level **Previous** undo is dropped.
- **PHASE is dropped.** Upstream's PHZ is also a phase distortion synth, so PHASE is not ported.
- **The plugin pool stays at upstream's 6 MB** (`PSYN_RAM_POOL_SIZE`), and sample memory on Plus and Mini shrinks to make room.

## Migration
- **Projects:** a project version step remaps each synth part's model from our index to the new engine list. A part on PHASE starts from its defaults, as in project version 21 (its parameters do not map onto PHZ).
- **`.patch` files:** factory patches are regenerated for the new IDs. User patches in our engines' folders have their ID rewritten once, on boot or on load, by folder (a MONO folder patch with ID 10 becomes MONO's new ID, not PHZ). PHASE patches are left on the card but no longer listed.
- **SD card:** `Patches/`, `Effects/` and `Themes/` move under `/System/`, with the release zip and docs to match.

### As built
- **Project file version 22** (`recoveryProjectVersion21`): each part's rc 2 model index maps to its old engine ID, then its new ID (`core/synth/LegacyEngines.cpp`), then its place in the plugin list. The part's workspace patch gets the new ID in place: the ID is the patch's first field and one byte long both before and after (10, 11, 14 become 32, 33, 34). A part on PHASE, or with a PHASE patch, loses its workspace patch and starts from its defaults. Nothing in the project struct changes.
- **Patch library:** on boot, the patches in `/Patches/<ENGINE>/` move to `/System/Synths/Patches/<ENGINE>/` with their new ID, so the rewrite goes by the ID in the file, not by folder. PHASE patches, and any whose name is already taken, stay in `/Patches/`.
- **Only the synth folders moved under `/System/`.** Upstream's commit also moved effects, themes, fonts and the config, and changed the Games browser; we kept ours, so `Effects/` and `Themes/` stay at the root of the card. The release's SD card zip holds `Effects/`, `Themes/` and `System/`.
- **Sample memory on Plus and Mini shrank by 4 MB**, not 6: the pool also took the last 2 MB of `EXTERNAL_RAM` headroom (99.2% used).
- **Fixed IDs:** MONO 32, GRIT 33, POLY 34, set in `synth-plugin-sdk/Makefile`.

## Risks
- **Inserts and buses:** our insert slots and bus outputs are attached to the synth parts in the files upstream rewrote (`synth_PolySynth`, `Synth.cpp`, `SynthEditor`, `mtAudioEngine`). They have to be re-attached to upstream's versions. This is the bulk of the work.
- **Memory:** the 6 MB plugin pool against about 2.5 MB of `EXTERNAL_RAM` headroom on IMX means sample memory shrinks by about 3.5 MB or more, on top of 512-row patterns and the display lists.
- **Original:** no synths, but the audio CPU commits must still fit its 86% flash and 97% external RAM.

