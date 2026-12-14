# The Last Light — Audio Design (UE5 Remake)

The current game generates **all** its audio live in the browser (Web Audio): no audio files.
Source: `js/systems/music.js` (music) and `js/systems/audio.js` (SFX). The remake should keep the *design*
and port it to **MetaSounds** (generative, parameter-driven) — or record it with real instruments and keep the generative
sequencing for variation. Preview renders of the current tracks were delivered with the v0.70 update.

## 1. Music

Three songs, cross-faded by game state (shelter ↔ exploring ↔ combat). Each song chooses chord progressions,
sections and melodies as it plays so it never loops identically.

### Shared engine
- Bus: dry + convolution reverb (~3.4 s, decay 2.4) into a gentle compressor (−16 dB, 3:1).
- Instruments: **felt piano** (sine partials 1/2/3/4 + soft hammer noise, closing low-pass), **plucked guitar**
  (Karplus–Strong), **pad** (two detuned saws per note through a slowly opening low-pass), **bass** (sine + triangle/saw),
  **music box** (sine with 2.76× and 5.4× partials), **bowed glass** (slow sine swell with vibrato), **drums** (kick, snare,
  hats, toms, noise riser), **dirty stab** (saw chord through tanh distortion), **drone + wind** layers.
- Sequencer: 16th-note steps scheduled ~350 ms ahead; slight swing and humanised timing.

### Hearth — the shelter
- 62 BPM, A minor with warm turns (Am–Fmaj7–C–G, Am–Em–F–E, Fmaj7–Cadd9–G–Am, Dm7–G–Cmaj7–Am), swing 6 %.
- New section every 8 bars: *intro* (piano on 1 and 3), *arp* (broken chords on 0/3/6/8/11/14), *melody*
  (4-note motif answered a bar later, alternating music box and piano), *sparse*.
- Pad holds every bar; bass on the downbeat (not in the intro).

### Ashes — exploring
- 74 BPM, D minor (Dm–C–B♭–A and variants), two bars per chord, swing 10 %.
- Drone on D2 + wind; picked guitar ostinato on the 8ths, notes randomly dropped (density 35–65 % by day,
  18–35 % at night); a second guitar answering by day; at night **glass tones** rubbing against the chord and a darker pad;
  a distant metal clank now and then.
- Day/night variant is picked on arrival (remake: switch at dusk with a slow cross-fade).

### Static — combat
- 118 BPM, E phrygian (Em–F–Em–D, Em–G–F–Em).
- Kick on 1, 2&, 3 (+ 3a every other bar), snare 2 and 4, 8th hats with an open hat, tom fill every 4th bar,
  8th-note bass ostinato (root, octave, ♭2 push), distorted stab every 2 bars, noise riser into every 8th bar, a high bell accent.

### Remake additions
Title theme (Hearth's motif on solo piano), stealth layer (Ashes thinned + heartbeat when an enemy is suspicious),
victory sting, game-over sting, the Hollow (ending: Hearth in a major key, full).

## 2. SFX list (current game → remake)

| Group | Sounds |
|---|---|
| UI | click, confirm, cancel, level up arpeggio, alert (double beep), dialogue blip |
| Movement | footsteps (surface types: dirt, concrete, wood, metal, water), sneaking steps, door, stairs, ladder |
| Searching | rustle (cloth/paper), container open (crate, locker, chest), lock picking clicks, lock jam, crowbar pry |
| Combat | melee swings/hits per weapon, punches, gunshots (pistol, shotgun, rifle), reload, empty click, miss, weapon breaks, hit grunts, deaths, drone/robot hits (metal + sparks), animal attacks |
| World | wind gusts, rain loop (muffled indoors/underground), thunder, fire crackle (barrels), crows, rats, distant machines, creepy ambient stingers |
| Shelter | stove, water dripping into the jug, generator hum, broom sweeping, flies buzzing (toilet bucket), digging/planting, Lily humming |
| Stealth | "?" suspicion sting, "!" spotted sting, takedown |

## 3. Mix

Music −18 LUFS integrated under gameplay, ducked −4 dB under dialogue; SFX bus; UI bus separate (own volume);
ambience bus with per-space reverb sends (street, interior, bunker). Settings: master, music, SFX, UI clicks, mute.
