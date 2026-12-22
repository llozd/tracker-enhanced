# Tasks

## Shared
- [x] Answer the open questions: neutral device names, presets ship as `.patch` files
- [x] `.patch` generator (`core/synth/presets/gen_presets.py`, `make patches`) and release packaging (`Patches/` in the effects zip)
- [x] Factory presets for MONO and GRIT
- [x] Reserve the `InstrumentTypeId` values (10 MONO, 11 GRIT, 13 PHASE, 14 POLY; 9 and 12 unused) and badges (`gen_synth_badge.py`, RAM_G slots from 129000)
- [ ] Register each engine as it lands (`registry.cpp`, `Synth::kSynthTypes`, model names, badge tables)
- [x] Shared ADSR, LFO, glide, noise and polyBLEP (`core/synth/engines/EngineKit.h`)

## Engines (one PR each)
- [x] SH-101 (MONO): ladder filter, ADSR, LFO, glide, 8 factory patches (host check: stable, idle after release)
- [x] MS800 (GRIT): wave generator (`gen_grit_waves.py`), step sequence, second tone, grit and bits, 12 factory patches (host check: stable, level matched)
- [x] PHASE: phase-distortion oscillators (8 waves as phase transfer functions blended by DCW), two lines with alternating waves and DCW envelopes, mix, ring and noise, key follow, 8 new factory patches (host check: stable on every wave and mode)
- [x] PROPHET (POLY): two oscillators with sync, mixer with noise, Poly-Mod (filter env and osc B to freq A, PW A, filter), four-pole low-pass with key track, filter and amp ADSRs, LFO, per-voice drift, 8 new factory patches (host check: stable with everything modulating)
- [ ] POLY: CPU at 6 voices on hardware
- [x] Never load a patch for another engine into a part
- [x] Project version 21: renumber `synthType` for the current model list

## Checks
- [ ] Project and `.patch` save and load for every new engine, and projects with existing engines unchanged
- [ ] CPU and memory checked on Plus (and Mini)
- [ ] README, CHANGELOG and `docs/synth_engines.md` for each engine (MONO, GRIT, PHASE and POLY)
