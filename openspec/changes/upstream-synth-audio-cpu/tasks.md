# Tasks

## Before
- [ ] Measure audio CPU on hardware now (Profiler CPU line), as the baseline
- [ ] Answer the open questions (PHZ vs PHASE, Previous, plugin pool size)

## Replace the synth layer
- [ ] Remove `libPolySynth.a`, our engine registry, model and badge tables, `isPatchForPart` and `synth-randomise`
- [ ] Merge upstream's synth library, `.psyn` loader, stock plugins, PHZ, OXIDE and randomiser
- [ ] Merge the audio CPU commits (`7482cc8`, `0238786`) and `1620e85`
- [ ] Take the `/System/` SD layout; update `make patches`, the release zip and docs
- [ ] Re-attach insert slots and bus outputs to the synth parts
- [ ] Size the plugin pool against sample memory; `make all` and memory regions on all three devices

## Rebuild our engines
- [ ] Assign fixed engine IDs above upstream's range
- [ ] Port MONO, GRIT and POLY (and PHASE if kept) to `.psyn` plugins with `randomizePatch()`
- [ ] Regenerate factory patches for the new IDs

## Migration
- [ ] Project version step: remap synth part models
- [ ] Rewrite the ID of user patches in our engines' folders
- [ ] rc 2 projects and patches open with the same engines and sound

## After
- [ ] Measure audio CPU on hardware again, against the baseline
- [ ] README, CHANGELOG, `docs/synth_engines.md`; mark `synth-engines` and `synth-randomise` as superseded
