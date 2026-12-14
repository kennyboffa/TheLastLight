# The Last Light — Improvements and Roadmap (UE5 Remake)

Proposals to make the remake better while keeping the core loop. Priority: **P1** must have for launch,
**P2** strongly recommended, **P3** nice to have. Each has a backlog entry in `Production/Backlog.csv`.

## 1. Mechanics improvements

### Pacing & time
- **P1 Longer days.** 1 real second = 1 game minute while exploring (day ≈ 17 real minutes), ×4/×8 fast-forward in the shelter. Re-tune need rates per real minute so a trip feels the same.
- **P1 Plan the day.** Morning planning screen: Lily's needs, today's weather, jobs, and how long a trip will take before you commit.
- **P2 Seasons.** Winter (cold = new need, fuel/clothing matter, snow tracks reveal you), spring rains, summer heat (thirst). Gives the 30–60 day run an arc.

### Exploration & stealth
- **P1 Light-based stealth.** Detection uses the actual light on the player (shadows, flashlight, fires), not just the time of day.
- **P1 Real interiors with depth.** Foreground/background layers, doors you can lean through, windows to look out, vertical stairs/ladders.
- **P2 Cover & hiding spots.** Hide behind cars, in lockers, in shadows; enemies search the last known position.
- **P2 Distractions.** Throw a bottle/stone to make noise elsewhere; leave a radio playing.
- **P2 Persistent enemy groups.** Raider gangs that remember you between visits, rebuild, take revenge on the shelter.
- **P3 Body handling.** Drag bodies out of sight; found bodies raise the alert level of an area.

### Combat
- **P1 Readable intent.** Enemies show their next action (move/attack/reload/flee) on your turn.
- **P1 Path and AP preview.** Hover a tile to see the path, AP cost and resulting hit %.
- **P2 Cover on the line.** Low cover objects on tiles: −hit chance for ranged attacks across them.
- **P2 Morale.** Enemies may flee or surrender when outnumbered or badly hurt (pairs with Talk).
- **P2 Called shots** with guns (legs to slow, arms to disarm) for extra AP.
- **P3 Throwables** (molotov, pipe bomb, smoke) crafted at the workshop.

### Shelter & simulation
- **P1 Walkable shelter.** Characters physically walk between rooms (already prototyped for cleaning); tasks via Smart Objects.
- **P1 Clear assignments.** A job board: queue tasks per person (clean, cook, craft, garden, guard).
- **P2 Survivor relationships.** Affinity between survivors, with Lily; arguments when mood is low; stories.
- **P2 Power & warmth.** Generator fuel, lights, heaters; cold nights lower health and mood.
- **P2 Water quality.** Dirty water sickness unless boiled/filtered (data exists: dirty water, purification).
- **P3 Expand the bunker.** Dig new rooms beyond the 3×2 grid.

### Characters & progression
- **P2 Perks.** Every few levels pick a perk instead of only stat points (e.g. "Silent step", "Field medic", "Haggler").
- **P2 Injuries per body part** (arm: worse melee, leg: slower, AP −1).
- **P3 Lily grows.** She learns skills (reading, first aid, gardening) and can help more over the run.

### Economy & world
- **P2 Trader reputation network.** Aldo and Vera react to each other; doing jobs for one may anger the other.
- **P2 More job types:** escort a survivor, deliver medicine to someone, find a missing person.
- **P3 Settlements map events.** Other groups appear on the world map over time.

### Narrative
- **P1 Ending sequence** and 2–3 alternative endings (see Narrative doc §2).
- **P1 Voice for Lily** (and the traders).
- **P2 Survivor personal stories.**
- **P2 Notes and radio broadcasts** that piece together what happened on Liberation Day.

### Quality of life
- **P1 Controller support, rebinding, accessibility** (UI doc §5).
- **P1 Tutorial as a playable first day** with contextual tips (already exists as tips; expand).
- **P2 Run statistics and journal timeline** on game over / win.

## 2. Milestones

| Milestone | Goal | Content | Rough size (small team of 4–6) |
|---|---|---|---|
| **M0 Pre-production** | Lock look (2.5D vs HD-2D), camera, scale, art style frames; tech spikes (GAS combat, awareness, MetaSounds music) | Style frames, 1 character blockout, grey-box street | 6–8 weeks |
| **M1 Vertical slice** | The whole loop for 1 day | Shelter (main + bedroom), Old Church location (street + rectory), 1 enemy type, stealth, combat, Aldo + trade, 1 Lily dialogue, morning autosave | 3–4 months |
| **M2 Alpha** | All systems in, content incomplete | All 11 locations grey-boxed, all enemies, crafting/building, chores, garden, raids, missions, jobs, events framework, saves, settings | 6–8 months |
| **M3 Beta** | Content complete | Final art for all locations/characters, all events and dialogue, VO, music, balancing vs. Systems Spec | 4–6 months |
| **M4 Release** | Polish, performance, Steam Deck, localization | Bug fixing, accessibility pass, store assets | 2–3 months |

## 3. Risks

- **Scope of 11 fully art-directed locations** — mitigate with strong modular kits and reuse, randomised dressing.
- **Turn-based combat feel in 3D** — prototype early (M0) with final camera.
- **Tone** (child in danger) — keep violence non-gratuitous, focus on care and quiet.
- **Balancing** a long survival run — use the web game's numbers as a baseline and automated sim runs (headless day simulation) to tune.
