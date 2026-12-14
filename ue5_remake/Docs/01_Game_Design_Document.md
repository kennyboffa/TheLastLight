# The Last Light — Game Design Document (UE5 Remake)

## 1. The game in one paragraph

A parent and their young daughter, Lily, hide in a bunker under a city taken over by an AI.
By day the parent goes out into the ruins to scavenge food, water, medicine and parts, sneaking past
drones, raiders and cultists, fighting only when they must. By night they come home, feed everyone,
build the shelter up, look after the survivors they've taken in, and try to keep Lily's spirits up.
Every trip outside raises the risk that the machines find the shelter. The goal is to keep Lily alive
long enough to find a cure for her sickness and escape to **the Hollow**, a settlement beyond the AI's reach.

## 2. Pillars (keep these whatever else changes)

1. **Protect Lily.** Every system ultimately feeds back to her: her hunger, her health, her mood, her sickness.
   If Lily dies, the game is over. If the parent dies, the game is over.
2. **The day is the resource.** Time only moves forward. Going out, searching, building, cleaning, sleeping —
   everything costs hours, and the night is deadly outside.
3. **Quiet beats loud.** Stealth, darkness, noise and suspicion matter more than firepower. Fights are tense,
   turn-based and costly; avoiding them is usually smarter.
4. **Scarcity with hope.** There is never enough, but the shelter slowly becomes a home: rooms, a garden, a dog,
   people who trust you, traders who give you better prices.
5. **Small human moments.** Lily's drawings, her questions, the stranger who needs a medkit. The story lives in
   these small choices, not in cutscenes.

## 3. Core loop

```
MORNING (06:00)            DAY (until 17:00 to set out)              EVENING (back by 23:00)          NIGHT
 autosave ─▶ check needs ─▶ pick a place on the world map ─▶ travel ─▶ explore (side view):          ─▶ shelter: unpack, cook,     ─▶ day
             assign tasks   pack, equip, bring a companion             sneak / search / fight / talk      craft, build, garden, clean,    transition,
             (craft, build,                                            trade, take jobs, find maps        play with Lily, talk, sleep     overnight
              clean, garden)                                            return home (or get stranded)                                     needs tick
```

Outer loop (days → weeks): build rooms and upgrades, recruit survivors, gain levels and skills,
unlock locations with maps, earn trader trust, manage AI suspicion and raids, find the antiviral for Lily
(day 15+), then choose when to leave for the Hollow (the win).

## 4. Setting

- **World:** the AI ("born from ten thousand servers") took over on "Liberation Day". Machines patrol the
  ruins; humans who resist hide. Some humans worship the AI (the Singularity cult). Raiders prey on everyone.
- **Tone:** quiet, bleak, tender. Night is dark and dangerous; dawn is the most hopeful moment of the day.
- **Region:** 11 locations around the shelter on a fog-of-war world map, from the nearby Outer Forest and Old
  Church to the Hospital and the Underground Bunker far out. See `DT_Locations.csv` and the Narrative doc.

## 5. Characters

| Character | Role |
|---|---|
| **The parent** (player; father or mother, named by the player) | The only one who explores. Has attributes, skills, a trait, equipment and levels. |
| **Lily** (the child) | Lives in the shelter. Has needs and mood; can do small tasks (cleaning). Falls sick on day 15. Talks to the parent (20 dialogue scenes). |
| **Survivors** | Recruited through events. Have needs, skills and a personality; can craft, clean, go on scavenging missions, or come exploring as an armed companion. Can leave if too depressed or die. |
| **Rex, the dog** | Found through an event from day 10. Lifts everyone's mood, guards the garden, must be fed. |
| **Brother Aldo** | Trader at the Old Church. Basic goods, an axe, gives jobs. |
| **Vera** | Trader at the mall. Better gear (vests, guns, meds), a shotgun, gives jobs. |
| **Wandering Trader** | Met in random events. |

## 6. Features at a glance (current web game)

**Shelter (management, side-cut view)**
- 6 rooms in a 3×2 grid (Main, Bedroom, Storage, Workshop, Infirmary, Security), each buildable and upgradable to level 3.
- 9 shelter upgrades (water filter, campfire, rain catcher, generator, radio dampener, defense barrier, extra beds, rubble garden).
- Tasks with real durations: sleep, eat, drink, craft, build, cook, play with Lily, clean.
- Filth: rooms get dirty after 2 days and filthy after 4, plus a toilet bucket. Cleaning ~30 min per room; the cleaner walks room to room.
- Rubble garden on the surface: plant, water (rain does it), harvest; pests; suspicion.
- Pop-up tags over the shelter show what needs doing (clean, empty bucket, harvest, water plants, repair).
- Raids when AI suspicion is high: fight at the hatch or hide and lose supplies.
- Survivor missions: send someone away for 8 h – 3 days to scavenge on their own.

**Exploration (side-scrolling areas)**
- 11 locations, each a ~112 m street of zones with enterable multi-floor buildings, rooms, furniture and containers.
- Persistent layouts (seeded per run) except 3 random locations.
- Search containers (takes time), loot bodies, pick up ground items; locked containers (lockpick or crowbar).
- Stealth: sneak, enemies patrol with vision cones, awareness meter, noise, takedowns from behind.
- Flashlight beam, burning barrels, day/night cycle, rain and storms with lightning.
- Random events (max 2 per day, 2 h apart, matched to the setting) with layered dialogue.
- Companion who follows, searches containers on their own, calls out danger and fights.
- Ambient life: rats, crows, wind in the bushes, paper blowing in the streets.

**Combat (turn-based, in the world, on a tile line)**
- Initiative by agility; ambush and surprise rules; AP per action; weapon reach in tiles.
- Hit chance and damage from weapon, skills, attributes, darkness, distance.
- Armor (ballistic vest), bleeding, infection, wounds; reload and magazines; weapon durability.
- Talk human enemies down (speech); flee if 3+ tiles away; companions act on their own.
- Plot Armor and Iron Man options.

**Character**
- 5 attributes, 8 skills, 7 traits, XP and levels; every stat has a real effect (see Systems Spec §6).
- Equipment doll: hands, light, chest, legs, back. Clothes give armor; backpacks give carry weight.

**World & meta**
- World map with fog of war, travel times, found area maps reveal new places, a bicycle halves travel.
- Traders with barter (3× markup), haggling, jobs (fetch / clear raiders / recover a package), trust and premium stock.
- Weather: clear, cloudy, rain, storms; the rain catcher fills water.
- Saves: manual save/load, morning autosave with "retry this morning", player profiles, Iron Man.
- Difficulty: Easy / Normal / Hard. Settings: volumes, scale, VHS effect, large text, auto-feed.

## 7. Keep vs. change in the remake

| Keep exactly | Improve | Replace |
|---|---|---|
| Parent + Lily premise, the shelter/expedition day loop, time as the main resource | Pacing (longer days, clearer time controls) | 2D canvas rendering → 3D (2.5D side view, see Tech Design) |
| Side-on exploration along a street with enterable buildings | Interiors with real depth (foreground/background layers, stairs you climb) | Text-heavy menus → CommonUI screens with controller support |
| Turn-based tile combat with AP, reach, ambush/surprise, talking down | Cover and positioning, readable intent, animations | Procedural Web Audio → MetaSounds (same music design) |
| Stealth: vision cones, awareness, noise, takedowns | Light/shadow-based detection using real lighting | Hand-placed 2D props → modular 3D kits |
| Needs (hunger, thirst, stamina, mood, HP), sickness, bleeding | Clearer feedback (diegetic cues, character barks) | |
| Shelter rooms, upgrades, chores, garden, survivors, dog | Shelter you can walk around in, rooms with visible upgrades | |
| Traders, jobs, trust, events, Lily's dialogues, story beats | Voice-over for Lily and traders, more event content | |
| Iron Man, Plot Armor, difficulty, morning autosave | | |

The full list of proposed improvements, with priorities, is in `08_Improvements_and_Roadmap.md`.

## 8. Win and lose

- **Lose:** the parent dies (combat, bleeding, starvation, collapsing outside and not returning), Lily dies,
  or AI suspicion reaches 100 (the AI finds the shelter).
- **Win:** after curing Lily (antiviral from the hospital), the "Time to Leave" event offers the journey to the Hollow.
- **Retry:** unless Iron Man is on, death offers "retry from this morning" (the morning autosave of the same run).

## 9. Target platform & audience

- PC (Steam) first; controller and keyboard/mouse equally supported; Steam Deck verified as a goal.
- Players who like *This War of Mine*, *Darkwood*, *Frostpunk*, *Fallout 1/2* (turn-based combat), *Mark of the Ninja* (2D stealth readability).
- Session length: one in-game day ≈ 15–25 minutes in the remake (see pacing in the Systems Spec).
