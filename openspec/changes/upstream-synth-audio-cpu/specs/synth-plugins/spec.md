## ADDED Requirements

### Requirement: Engines load as plugins
Every synth engine, stock and Tracker Enhanced, SHALL load as a `.psyn` plugin from the SD card, with no closed-source library linked into the firmware.

#### Scenario: Pick an engine
- **WHEN** the user picks any engine on a synth part
- **THEN** it loads from `/System/Synths/` and plays its init patch

### Requirement: Existing work carries over
Projects and `.patch` files saved with rc 2 SHALL open with the same engines and parameters, except on PHASE, which was removed.

#### Scenario: rc 2 project
- **WHEN** a project with parts on MONO, GRIT and POLY saved with rc 2 is opened
- **THEN** each part has the same engine and parameters as before

#### Scenario: rc 2 project using PHASE
- **WHEN** a project with a part on PHASE saved with rc 2 is opened
- **THEN** that part starts from its defaults, and the other parts are unchanged

#### Scenario: User patch with an old ID
- **WHEN** a user patch saved on MONO with rc 2 is loaded
- **THEN** it loads on MONO, not on the upstream engine that now uses its old ID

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
