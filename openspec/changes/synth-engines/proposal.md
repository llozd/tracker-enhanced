# Synth engines

**Status: superseded** by [upstream-synth-audio-cpu](../upstream-synth-audio-cpu/proposal.md): MONO, GRIT and POLY are now `.psyn` plugins and PHASE is gone (PHZ replaces it).

**Platforms:** Plus and Mini only. Synth engines need `FEATURE_SYNTH`, which is off on the Original.

## Why
The Tracker's synth engines lack a monosynth voice, a gritty digital wave module, phase distortion and an analog polysynth. Adding them gives the Tracker's synth parts more range.

## What changes
Four new engines, added alongside the existing ones (ACD, FAT, VAP, WTFM, PERC, DIRT, CHIP), none removed:

| Engine | What it is |
| :--- | :--- |
| SH-101 | Monosynth: saw, pulse, sub and noise into a resonant 4-pole low-pass |
| MS800 | Digital wave module: sequences of 8-bit single-cycle waves, unfiltered and aliasing, with an optional second tone |
| PHASE | CZ-style phase distortion synth |
| PROPHET | Prophet-5 style analog polysynth |

Each engine is a `CustomSynthVoice` (`docs/custom_synth_sdk.md`) in `core/synth/engines/`, with its own patch parameters, macros, badges and init patch.

## Licensing
- PHASE and PROPHET are written from the instruments' published architecture. Sequential's factory programs are not shipped.

## Decisions
- **No other makers' trademarks on the device.** Model names, badges and patch folders use neutral names. Docs may still describe an engine as "after the Roland SH-101", as the `realtime-effects` record does. Working names, which can be changed before release:

  | Engine | Device name |
  | :--- | :--- |
  | SH-101 | `MONO` |
  | MS800 | `GRIT` |
  | PHASE | `PHASE` |
  | PROPHET | `POLY` |

- **Presets ship.** Every engine ships factory `.patch` files under `/Patches/` on the SD card, with the factory patches' layout and the device names above.

## Out of scope
- The Original Tracker.
