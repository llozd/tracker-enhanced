## ADDED Requirements

### Requirement: Outputs send the current block
The line output and the USB audio output SHALL send the block mixed in the same audio update, not the one before.

#### Scenario: Note to sound
- **WHEN** a note is triggered
- **THEN** it reaches the outputs one audio block (about 2.9 ms) sooner than before, and sounds the same
