## ADDED Requirements

### Requirement: Same screens, less work
Every screen SHALL look the same as before, while the display code only sends what changed to the display chip, and nothing when the frame is unchanged.

#### Scenario: Idle screen
- **WHEN** nothing on screen changes
- **THEN** the display code does not use the SPI bus

#### Scenario: Busy screen
- **WHEN** the pattern view scrolls during playback
- **THEN** it draws at least as smoothly as before, with lower display CPU
