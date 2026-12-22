# Tasks

- [ ] Measure audio CPU on hardware now (Profiler CPU line), as the baseline
- [ ] Answer the open questions (SD layout, memory, Original, PHZ vs PHASE, order)
- [ ] Bring in upstream's synth library source and `.psyn` loader, remove `libPolySynth.a`
- [ ] Port MONO, GRIT, PHASE and POLY to `.psyn` plugins with the same `InstrumentTypeId` values
- [ ] Take the stock `.psyn` engines and `Voice Sleep` / `tickIdle()`
- [ ] Port the `core/libs/Audio` and `fastmem` parts of `7482cc8` and `0238786`, checked against inserts and buses
- [ ] Projects and `.patch` files from rc 2 load with the same engines and sound
- [ ] `make all` and memory regions on all three devices
- [ ] Measure audio CPU on hardware again, against the baseline
