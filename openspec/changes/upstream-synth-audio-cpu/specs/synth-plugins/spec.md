## ADDED Requirements

### Requirement: Engines load as plugins
Every synth engine, stock and Tracker Enhanced, SHALL load as a `.psyn` plugin from the SD card, with no closed-source library linked into the firmware.

#### Scenario: Pick an engine
- **WHEN** the user picks any engine on a synth part
- **THEN** it loads from `/System/Synths/` and plays its init patch

### Requirement: One randomiser
Every engine SHALL randomise through its own `randomizePatch()`, and the result SHALL always be playable.

#### Scenario: Randomise
- **WHEN** the user randomises a patch on any engine
- **THEN** the part makes a sound, with no stuck, silent or very slow envelope

### Requirement: Lower audio CPU
Audio CPU SHALL be lower than the measured baseline with the same project, on every device the change applies to.

#### Scenario: Same project, before and after
- **WHEN** a busy project (sample tracks, synth parts, inserts) plays on the old and new firmware
- **THEN** the Profiler shows lower audio CPU on the new firmware
