# Tasks

## Before
- [ ] Measure audio CPU on hardware now (Profiler CPU line), as the baseline
- [x] Decide: drop PHASE, drop Previous, keep the 6 MB plugin pool

## Replace the synth layer
- [x] Remove `libPolySynth.a`, our engine registry, model and badge tables, `isPatchForPart` and `synth-randomise`
- [x] Merge upstream's synth library, `.psyn` loader, stock plugins, PHZ, OXIDE and randomiser
- [x] Merge the audio CPU commits (`7482cc8`, `0238786`) and `1620e85`
- [x] Take the `/System/` SD layout for the synth folders only; update `make patches`, the release zip and docs
- [x] Re-attach insert slots and bus outputs to the synth parts
- [x] Shrink sample memory for the 6 MB plugin pool; `make all` and memory regions on all three devices

## Rebuild our engines
- [x] Assign fixed engine IDs above upstream's range
- [x] Port MONO, GRIT and POLY to `.psyn` plugins with `randomizePatch()`
- [x] Regenerate factory patches for the new IDs

## Migration
Dropped: only the maintainer has used the custom engines so far, and starts projects again.
- [x] ~~Project version step: remap synth part models, reset parts on PHASE~~ (written, then removed)
- [x] ~~Rewrite the ID of user patches in our engines' folders~~ (written, then removed)

## After
- [ ] Measure audio CPU on hardware again, against the baseline
- [x] README, CHANGELOG, `docs/synth_engines.md`; mark `synth-engines` and `synth-randomise` as superseded
