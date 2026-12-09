# Formation, next design (Melody, Drums, Ambient)

Status: **agreed on paper, not built yet.** The code in this repository is v1.9: FORMATION, LANES and DRIFT, with the scenes. This file is the plan that replaces the three models; the open items are listed at the end.

## 1. The idea

Formation has three modes that run **at the same time** on one clock and one playhead: **Melody**, **Drums**, **Ambient**. One mode is *in focus* (the one you edit); the other two keep playing and stay visible on the screen. The A-to-B crossfade stays: it is the selling point of Formation.

| Mode | Tracks | Sound |
|---|---|---|
| **Melody** | 2: instrument A, instrument B (crossfaded) | Subtractive synthesis: oscillator, filter, envelopes. Melody and bassline; chords are covered by the chord generator |
| **Drums** | 8 voices: KICK, TOM, BRUSH, RIM, HAT, OPEN, CLAP, RIDE | Dry: no effects. Triggers with chance, ratchet, fill, inverse conditions and parameter locks |
| **Ambient** | 4 instruments (below) | Physical models, nothing Melody can make |

Ambient's four instruments (a family each; ALGORITHM picks the variant inside it):

| Key | Instrument | Variants |
|---|---|---|
| OP1 | **Drone**: slow evolving partials that beat against each other | tanpura-like strings, harmonic series, beating pair, sub |
| OP2 | **Bowed**: bowed string or glass harmonica, friction and sympathetic resonance | cello, violin, glass, bowed metal |
| OP3 | **Bells and Bowls**: inharmonic struck partials | bell, bowl, chime, glass |
| OP4 | **Slicer**: captures the Ambient bus and replays it as long and short slices, randomised | long, short, random, reverse |

## 2. The hardware and what every control does

Layout (from the photo of the FM-1): top left MASTER and SELECT, below them PRESETS and ALGORITHM, then OCT- and OCT+; the screen; KNOB1 to KNOB4 top right; two rows of six buttons (FX SEL ENV LFO EDIT GLO / HOME SAVE ARP SEQ PLAY-STOP REC); 11 upper keys printed OP1 OP2 OP3 | OP4 OP5 | OP6 PIT GLO | MONO POLY | (blank); 16 lower keys. The printed legends belong to the stock firmware and are ignored: the screen's hint strip says what each control does.

| Control | Melody | Drums | Ambient |
|---|---|---|---|
| MASTER | master volume | same | same |
| PRESETS | bank | drum kit (in SEQ, as STARFISH) | bank |
| SELECT | preset of the selected instrument | drum voice (or OP1 to GLO) | preset of the selected instrument |
| ALGORITHM | **A to B crossfade, on every screen** | drum bus flavour (6 modes, as STARFISH's Drum Bus) | variant of the selected instrument |
| OP1 / OP2 | instrument A / B | voices 1 and 2 | instruments 1 and 2 |
| OP3 to GLO | (free) | voices 3 to 8 | OP3, OP4: instruments 3 and 4 |
| MONO / POLY | voice mode of the selected instrument | free | voice mode of the selected instrument |
| blank key | mute the selected track | same | same |
| lower keys | play notes (with SEQ: the 16 steps) | the 16 steps of the selected voice | chord degrees |

**HOME is the shift key** for what crosses modes: HOME+OCT- / HOME+OCT+ = previous / next mode; HOME+OP1, OP2, OP3 = mute Melody, Drums, Ambient; HOME+SAVE = memorise, again = recall.

**Stage (HOME screen) knobs**, one pattern for all modes: K1 *what* (a selection), K2 *how much*, K3 *tone*, K4 *feel or space*.

| | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| Melody | play style (direction) | density | cutoff of the selected instrument | space (echo and room) |
| Drums | genre pattern (16) | density | kit tone | swing |
| Ambient | chord progression style | movement | brightness | bloom |

With a page open, K1 to K4 turn that page's four dials.

## 3. The buttons and their pages

Each button has at most two pages (1/2, 2/2) of four dials, except where noted. A page stays open when you change mode with HOME+OCT: you land on the same button's page of the next mode (no menu diving). Page names are shown with n/N.

| Button | Melody | Drums | Ambient |
|---|---|---|---|
| **FX** | 1/2 ECHO & ROOM: Echo, Time, Feedback, Space. 2/2 COLOUR & MOTION: Chorus, Tape, Crush, Drive | none: the mascot dances; drums stay dry | 1/1 ATMOSPHERE: Shimmer, Cloud, Bloom, Tide |
| **SEL** | **MIXER**, one page, all levels (see 4) | same | same |
| **ENV** | AMP ENV (A, D, S, R), FILTER ENV (A, D, Amount, R) | AMP ENV (Attack, Decay, Hold, Curve), PITCH ENV (Amount, Decay, Curve, Gate) | AMP ENV (slow attack, D, S, R), FILTER ENV |
| **LFO** | LFO 1, LFO 2: Rate, Depth, Shape, Destination | same | same |
| **EDIT** | OSCILLATOR (Engine, Detune, Pulse width, Unison), FILTER (Type, Cutoff, Resonance, Drive) | VOICE 1 (Tune, Decay, Tone, Level), VOICE 2 (Click, Pitch drop, Drive, Pan) | the instrument's own model dials, 2 pages |
| **ARP** | follows the selected instrument: 1/2 rate and direction (Speed, Direction, Range, Latch), 2/2 feel (Gate, Accent, Swing, Humanise). Hold: arp and latch | 1/2 RATCHET (Count, Rate, Chance, Decay), 2/2 FILL (Pattern, Trigger, Length, Amount). Hold: ratchet on/off | 1/2 STRUM (Spread, Direction, Humanise, Voices), 2/2 PROGRESSION (Style, Change chance, Bars per chord, Inversion). Hold: progression on/off |
| **SEQ** | 1/2 STEPS (Gate, Tie, Accent, Chance), 2/2 PATTERN (Length, Direction, Rotate, Degree) | 3 pages: PATTERN (genre of 16, loop bars, variation), DRUM STEPS (Chance, Ratchet, Condition, Lock), GROOVE & BUS (Swing, Humanise, Bus amount, Sidechain) | 1/2 CHORDS (chord per bar, change chance, voicing, length), 2/2 MOTION (Drift, Spread, Evolve, Hold) |
| **GLO** | 4 pages, same in every mode: TIME & KEY (Tempo, Bars, Scale, Root), FEEL (Quantise, Swing, Count-in, Metronome), RANDOMISER (twist rolls a scope), SYSTEM (MIDI channel blocks, Clock, Bluetooth, Theme) | | |
| **HOME** | performance screen. Hold: peek at all three modes (open) | | |
| **SAVE** | tap: save the project (all three modes), then pick a slot key | | |
| **REC** | tap: record (notes in Melody, pad hits in Drums, knob moves in Ambient). Hold: the clear screen, SELECT picks Melody, Drums, Ambient or the current mode; OCT+ wipes, OCT- cancels | | |
| **PLAY/STOP** | starts and stops all three modes | | |
| **OCT- / OCT+** | octave | (free: see open items) | register |

Dialogs: **OCT+ is YES, OCT- is NO** everywhere. Only destructive actions (clear, overwrite, delete) ask. Randomise and recall apply at once with a banner: OCT- undoes, OCT+ keeps, ignoring it keeps.

LFO destinations: level, pan, pitch, cutoff, timbre; effects (echo, space, chorus, tape, crush, shimmer, cloud, bloom, always smoothed and capped so they cannot spike); playhead direction; trance gate pattern or rate (as STARFISH); swing, chance, ratchet count. Drums: tune, decay, tone, drive instead of the filter ones.

Drum patterns (16): Techno, House, Electro, Break, Acid, Trap, DnB, Dubstep, Synthwave, Afrobeat, Minimal, Garage (STARFISH's twelve) plus Boom-bap, Disco, Dembow, Trip-hop. Loop 1 to 4 bars. Arp directions follow Spaces Command: forward, ping-pong, drifting random walk, reverse, forward with skips, all in the scale.

## 4. The mixer (SEL)

One page, all levels at once: bars for A, B, the 8 drum voices and the 4 Ambient instruments, grouped by mode, each with a meter. SELECT moves the cursor. K1 level of the cursor track, K2 pan, K3 level of that mode, K4 stereo width. The blank key mutes the cursor track. Drums have no sends (they are dry).

## 5. The screen

A thin **rail** along the top in every screen: three tabs, one colour per mode, the focused one large; the other two small strips with their activity, mute mark and the shared playhead across all three. The **stage** below is the focused mode's scene (the current scenes, redone per mode). A **dock** at the bottom shows the four dials with labels when a page is open (no "halved" pages). A **hint strip** labels the encoders and knobs on every screen. Drums' FX screen shows the mascot dancing.

## 6. Sound engine notes (from reading STARFISH)

STARFISH is float DSP with 8 voices on one patch; its drums join after the effects, dry; the synth bus is ducked by the kick; shimmer and cloud use a shared small send buffer; the reverb is four combs and two allpass filters with five eras; a trance gate sits at the head of the chain; the master is a high-pass, a compressor and a soft limiter; it publishes RMS, a scope and bands for the screen. For Formation: integer DSP as now, three buses (Melody, Drums, Ambient), the sidechain from the kick onto the other two, sends rather than inserts where possible (the FM-1 has little headroom), and scenes driven by the real audio level.

MIDI channels (proposal, each block movable): Melody 1-2, Ambient 3-6, Drums 7-14, 15-16 spare.

## 7. Open items

1. **Mascot**: three birds in formation (one per mode), one mascot like STARFISH's, or none. Default: the birds.
2. **HOME hold** (peek at the three modes) and what HOME+SAVE memorises (default: all three modes; with a mode held, only that mode).
3. **OCT-/OCT+ in Drums** (free now that PRESETS is the kit): previous/next pattern page, tune of the selected voice, or rotate the pattern.
4. **CPU**: read the DSP percentage on the FM-1 with v1.9 first; subtractive voices with filters cost more than the FM ones; budget the voice count from that. Bowed strings are the heaviest Ambient model.
5. **RAM** for the Slicer buffer (about 1.5 s of mono audio is roughly 50 KB): check the free RAM first.
6. **Projects**: six or more sound records per project do not fit the 234-byte slot; slots grow (about 1.3 KB a project, 16 slots about 21 KB of flash). Saved v1.9 presets are lost, so do it before release.
7. **ARP/EDIT/ENV pages follow the selected instrument**: proposed, not yet confirmed.
8. **The look**: backdrops and glow scenes exist for v1.9 (tools/gen_backdrops.py); photoreal graphics would need real images supplied by you.
