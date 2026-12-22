# Tracker Enhanced Synth Engines (Tracker+ and Tracker Mini)

Tracker Enhanced adds synth engines alongside the stock ones (ACD, FAT, VAP, WTFM, PERC, DIRT, CHIP). Pick one as the **Model** of a synth part on the instrument's parameter screen. Like the stock engines, they are not available on the Original Tracker.

Factory patches come in the release's `Patches/` folder: copy it to the root of the microSD card, next to `Effects/`.

---

## MONO

A one-oscillator monosynth after the Roland SH-101. A saw, a pulse with variable width, a sub oscillator and noise are mixed into a resonant four-pole low-pass. One envelope drives both the filter and the amplifier, as on the original. Up to 4 voices: set the part's Polyphony to 1 for the classic mono behaviour, with Glide Mode Legato for slides.

| Section | Parameter | What it does |
| :--- | :--- | :--- |
| **Oscillator** | Saw, Pulse, Sub, Noise | The level of each source |
| | Sub Mode | 1 Oct Square, 2 Oct Square or 2 Oct Pulse (25 %) |
| | Pulse Width | 0 % is a square, 100 % a thin pulse |
| **Filter** | Cutoff | 30 Hz to about 8.7 kHz |
| | Resonance | At the top the filter rings on its own; high settings take some bass away, as on the original |
| | Env Amount | How far the envelope opens (positive) or closes (negative) the filter |
| | Key Track | How much the cutoff follows the keyboard (50 % is half a semitone per semitone) |
| **LFO** | LFO Wave, LFO Rate | Sine, triangle, saw, square or sample & hold, 0.05 to 20 Hz |
| | LFO > Pitch, LFO > Filter, LFO > PW | Vibrato, filter wobble and pulse-width modulation |
| **Envelope** | Attack, Decay, Sustain, Release | The envelope for the filter and the amplifier |
| **Voice** | Tune, Fine, Glide Mode, Glide Time, Volume | Glide Mode: Always, Overlap or Legato |

Macros: Cutoff, Resonance, Env Amount, Pulse Width, Sub / Noise and Decay / Release. Velocity controls the volume.

Factory patches (24): Mono Bass, Sub Thump, Pulse Lead, Fat Saw Lead, Reso Zap, Noise Hit, String Pad, Hollow Pwm, Acid Line, Squelch Bass, Deep Sub, Rubber Bass, Wobble Bass, Soft Lead, Scream Lead, Porta Lead, Pwm Strings, Laser Zap, Kick Blip, Noise Hat, Snare, Brass Stab, Arp Pluck, Random Bleeps.

---

## GRIT

A digital wave module after the Cheetah MS800. There is no filter, as on the original: the sound is a sequence of 8-bit companded single-cycle waves played without interpolation, so it aliases and grits as that ROM did. A tone steps through the waves (each step a wave and a level, held for a time and crossfaded into the next), then ends, loops or turns back. A second tone can be layered, transposed and detuned. Up to 8 voices.

The 21 waves: SINE, TRI, SAW, SQR, P25, P12, ORGN, OCTV, FIFT, HOLW, BUZZ, AH, EE, BELL, SYNC, RESO, FOLD, RHRM, NOIS, DUST and STEP. They are drawn for this engine, not read from the original's ROM.

| Section | Parameter | What it does |
| :--- | :--- | :--- |
| **Wave** | Wave | The first step's wave |
| | Steps | How many steps the sequence has: 1 is a plain wave, up to 16 |
| | Step Time | How long a step lasts, 1 ms to 10 s |
| | Crossfade | The share of a step spent fading into the next: 0 is a hard switch |
| | Jump | How many waves each step moves on, -10 to 10 |
| | Loop | After the last step: End holds it, Loop starts again, Ping-Pong turns back |
| **Sequence** | Level Step | Below 0 each step is quieter (6 dB a step at -100 %), above 0 each louder, up to the last at full level |
| | Random | The chance that a step takes a random wave |
| | Vel > Wave | Velocity moves the first wave on (up to 10 waves) |
| | Grit | Holds samples, down to about 2.8 kHz |
| | Bits | Drops bits below the original's 8 |
| **Layer** | Layer | The second tone's level |
| | Layer Wave, Layer Trans, Layer Detune | Its first wave against Wave, its transposition (±24) and detune (±50 cents) |
| | Layer Time | Its step time, ×0.25 to ×4 |
| **Envelope** | Attack, Decay, Sustain, Release, Vibrato Rate, Vibrato Depth | The amplitude envelope and a vibrato |
| **Voice** | Tune, Fine, Glide Mode, Glide Time, Volume | |

Macros: Wave, Step Time, Crossfade, Jump, Layer and Grit / Bits. Velocity controls the volume.

Factory patches (24): Digi Saw, Grit Bass, Wave Choir, Seq Organ, Chip Arp, Dust Keys, Ping Pad, Alias Lead, Noise Sweep, Step Rhythm, Glass Scan, Random Bits, Sine Bass, Drawbar Organ, Vox Choir, Bell Steps, Buzz Lead, Fold Scan, Sync Sweep, Reso Pad, Lo-Fi Keys, Dust Hats, Step Seq Bass, Random Arp.

---

## PHASE

A phase distortion synth in the manner of Casio's CZ series. Each oscillator reads a cosine through a bent phase: **DCW** sets how far it bends, from a pure sine at 0 to the full wave shape at 100 %. Two lines, each with two waves that alternate cycle by cycle, their own DCW envelope and a level; the second line can be detuned, mixed or ring modulated. Up to 8 voices.

Waves: Saw, Square, Pulse, Double Sine, Saw-Pulse and the three resonance waves (Reso Saw, Reso Tri, Reso Trap), whose resonant peak rises with DCW. Wave B can be Off (Wave A every cycle).

| Section | Parameter | What it does |
| :--- | :--- | :--- |
| **Line 1, Line 2** | Wave A, Wave B | The two waves the line alternates between, cycle by cycle |
| | DCW | The distortion before the envelope: 0 is a sine |
| | DCW Env | How far the DCW envelope adds to (or takes from) DCW |
| | DCW Att, Dec, Sus, Rel | The line's DCW envelope, which sweeps the timbre like a filter envelope |
| **Lines** | Line Mode | Line 1, Line 2, 1 + 2 (mixed) or 1 × 2 Ring |
| | L2 Level, L2 Detune, L2 Fine | Line 2's level in 1 + 2, its transposition (±24) and fine detune |
| | Noise | Noise modulation for a rough, breathy edge |
| | Key Follow | Less distortion for high notes, as on the original (keeps the top end clean) |
| **Amplifier** | Attack, Decay, Sustain, Release, Vibrato Rate, Vibrato Depth | The amplitude envelope and a vibrato |
| **Voice** | Tune, Fine, Glide Mode, Glide Time, Volume | |

Macros: DCW, DCW Env, DCW Decay, Detune, L2 Level and Noise. Velocity controls the volume.

Factory patches (24): Phase Brass, Phase Bass, Reso Sweep, Glass Piano, Square Organ, Ring Bell, Wire Pad, Pulse Lead, Square Bass, Reso Bass, Synth Strings, Warm Pad, E-Piano, Clav, Bell Tree, Vocal Reso, Brass Swell, Harp, Trap Lead, Noise Sweep, Octave Lead, Perc Blip, Alt Wave Organ, Ring Drone.

---

## POLY

An analog polysynth voice in the manner of the Sequential Prophet-5. Two oscillators with sync, a mixer with noise, Poly-Mod, a four-pole low-pass with its own envelope, and an LFO. Each voice has its own small tuning error (Drift), like a real voice card. Up to 6 voices.

| Section | Parameter | What it does |
| :--- | :--- | :--- |
| **Oscillators** | A Shape, A Pulse Width, A Tune | Oscillator A: saw, pulse or both |
| | Sync | Oscillator A restarts with B (hard sync) |
| | B Shape, B Pulse Width, B Tune, B Fine | Oscillator B: saw, triangle, pulse or two of them |
| | B Low Freq | B runs as a slow modulator (about 2 Hz, set by B Tune) |
| | B Keyboard | Off: B keeps its pitch whatever note is played |
| **Mixer & Poly-Mod** | A Level, B Level, Noise | The mixer |
| | PM Filt Env, PM Osc B | How much the filter envelope and oscillator B modulate... |
| | PM > Freq A, PM > PW A, PM > Filter | ... oscillator A's pitch (up to 3 octaves), A's pulse width and the filter |
| **Filter** | Cutoff, Resonance | A four-pole low-pass, 20 Hz to about 18 kHz; at the top it rings on its own |
| | Env Amount | How far the filter envelope opens (or closes) it |
| | Key Track | Off, Half or Full |
| | Filt Attack, Decay, Sustain, Release | The filter envelope (also a Poly-Mod source) |
| **Amp & LFO** | Attack, Decay, Sustain, Release | The amplifier envelope |
| | LFO Rate, LFO Wave | Triangle, saw or square |
| | LFO > Pitch, LFO > PW, LFO > Filter | Vibrato, pulse-width modulation and filter wobble |
| **Voice** | Drift, Tune, Fine, Glide Mode, Glide Time, Volume | |

Macros: Cutoff, Resonance, Env Amount, Poly-Mod, Mod Wheel (LFO to pitch and filter) and Release. Velocity controls the volume.

Factory patches (24): Warm Brass, Sync Lead, Poly Strings, Bell Mod, Fat Bass, Pwm Pad, Filter Pluck, Wobble Keys, Brass Section, Lush Pad, Sync Sweep Lead, Clav Funk, Pulse Organ, Sub Bass, Reso Pluck, Polymod Bell, Noise Sweep Fx, Vibrato Lead, Warm Keys, Sweep Strings, Unison Bass, Pwm Lead, Reso Sweep Pad, Perc Blip.
