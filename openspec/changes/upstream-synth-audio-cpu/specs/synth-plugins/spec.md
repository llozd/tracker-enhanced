## ADDED Requirements

### Requirement: Engines load as plugins
Every synth engine, stock and Tracker Enhanced, SHALL load as a `.psyn` plugin from the SD card, with no closed-source library linked into the firmware.

#### Scenario: Existing projects
- **WHEN** a project or `.patch` saved with rc 2 is opened
- **THEN** each synth part has the same engine and parameters as before

### Requirement: Lower audio CPU
Audio CPU SHALL be lower than the measured baseline with the same project, on every device the change applies to.

#### Scenario: Same project, before and after
- **WHEN** a busy project (sample tracks, synth parts, inserts) plays on the old and new firmware
- **THEN** the Profiler shows lower audio CPU on the new firmware, and the audio sounds the same
