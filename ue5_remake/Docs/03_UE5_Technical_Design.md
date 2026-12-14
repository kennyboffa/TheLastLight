# The Last Light — UE5 Technical Design

Target: **Unreal Engine 5.9**, PC (Windows/Steam, Steam Deck), C++ core + Blueprint content.
The features used below (Gameplay Ability System, Enhanced Input, CommonUI, StateTree, Smart Objects,
MetaSounds, Niagara, Lumen, World Partition / Level Instances, Data Tables/Assets, Gameplay Tags)
have been in the engine since the 5.1–5.5 cycle. Check the 5.9 release notes for anything renamed or
promoted out of experimental (e.g. MegaLights) before locking the plan.

## 1. View and camera: 2.5D side view

The game's identity is a **side-on** view: a street you walk left/right, buildings you step into,
a shelter seen in cross-section. Keep that, in 3D:

- **Exploration:** full 3D environments, gameplay constrained to a lane (X axis), camera at ~35–45° FOV,
  perpendicular to the lane, slight downward pitch (5–8°), soft lead in the walking direction.
  Background layers (skyline, far ruins) are real geometry/cards giving parallax for free.
- **Interiors:** buildings are Level Instances streamed in when you use a door; each floor is a lane with
  rooms side by side; stairs move you between floor lanes.
- **Shelter:** a **cutaway** of the bunker (front wall removed), camera on a dolly that pans/zooms between rooms;
  the surface (hatch, rain catcher, garden) above. Characters walk room to room via navmesh.
- **Combat:** same camera, zooms in slightly; tiles are shown as a subtle floor decal strip along the lane.
- **World map:** a separate 3D table-top map (paper map on a desk in the shelter, lit by a lamp) or a stylized UMG map.

Alternative look (decide in pre-production): **HD-2D** — keep the hand-drawn pixel characters as sprites
(Paper2D/PaperZD flipbooks) inside a lit 3D world. Cheaper characters, very distinctive, keeps the original art's soul.
The systems design below works for both.

Units: **1 web pixel = 4 cm**. Lane length per location 2800 px ≈ 112 m. Combat tile 40 px = 1.6 m.

## 2. Modules and code layout

```
Source/
  TheLastLight/              Game module (C++)
    Core/        GameInstance, GameMode(s), PlayerController, CheatManager
    Data/        TLLDataRows.h (row structs), UTLLDataSubsystem (loads/looks up tables), DataAssets
    Time/        UTLLTimeSubsystem
    Survival/    UTLLSurvivalComponent (needs), UTLLSurvivalSubsystem (shelter-wide ticks)
    Abilities/   GAS: AttributeSets, GameplayAbilities, GameplayEffects, ExecCalcs
    Combat/      UTLLCombatSubsystem (turn manager), tile grid helpers, combat log
    Stealth/     UTLLAwarenessComponent, noise events (AI Perception + custom awareness)
    AI/          StateTree tasks/conditions, enemy archetypes, companion
    Inventory/   UTLLInventoryComponent, equipment, loot rolling
    Shelter/     rooms, tasks (Smart Objects), chores, garden, raids, missions
    World/       locations, zones, buildings, procedural layout + persistence
    Trade/       traders, barter, jobs, trust
    Narrative/   events, dialogue runner, story queue
    Save/        UTLLSaveGame, UTLLSaveSubsystem (profiles, autosave, Iron Man)
    UI/          CommonUI base widgets, view models (UMG ViewModel plugin)
    Audio/       music director (MetaSounds), ambience
  TheLastLightEditor/        Editor-only: data import validation, map tools
Content/TLL/
  Data/       DataTables (from ue5_remake/Data), DataAssets
  Characters/ Parent, Lily, Survivors, Traders, Dog
  Enemies/    Raider, Bandit, Cultist, Chief, Drones, Robots, Animals
  Environments/  Kits (Urban, Suburb, Rural, Industrial, Forest, Interior), Locations/
  Shelter/    Rooms, props, surface
  Props/  Weapons/  Items/  VFX/  Audio/  UI/  Maps/
```

## 3. Game framework

| Class | Responsibility |
|---|---|
| `UTLLGameInstance` | Owns the run (current profile, run id, difficulty, Iron Man, Plot Armor), survives map travel. |
| `UTLLTimeSubsystem` (GameInstance subsystem) | Game clock (day, minute), time scale (1×/2×/4×, paused in menus), broadcasts `OnMinute`, `OnHour`, `OnDayEnd`, `OnNewDay`; night factor curve. |
| `UTLLSurvivalSubsystem` | Hourly ticks for everyone (needs, sickness, morale, dog, chores, suspicion, garden), overnight update, story triggers. |
| `ATLLExploreGameMode` | Loads a location, generates/restores layout, spawns encounters, handles leave/return, nightfall. |
| `ATLLShelterGameMode` | Shelter level, task assignment, raids, missions. |
| `UTLLCombatSubsystem` (World subsystem) | Turn order, AP, tile positions, resolution, log, ends combat. |
| `UTLLSaveSubsystem` | Profiles, manual saves, morning autosave, Iron Man erase. |
| `UTLLNarrativeSubsystem` | Event eligibility (setting, day, cooldowns, 2/day cap), dialogue runner, story queue. |

## 4. Characters and the Gameplay Ability System

Use GAS for everything numeric so effects stack cleanly and are data-driven.

**Attribute sets**
- `UTLLVitalsSet`: Health, MaxHealth, Hunger, Thirst, Tiredness, Depression, Armor, BallisticArmor, CarryCapacity.
- `UTLLStatsSet`: Strength, Agility, Perception, Intelligence, Charisma + the 8 skills.
- `UTLLCombatSet`: ActionPoints, MaxActionPoints, Accuracy, DetectRange.

**Gameplay Effects** (infinite/periodic): Bleeding (period = 1 game hour, −2 HP; in combat the combat system applies 1–3/round), Infected (−0.4/h), Wounded (tag), Sleeping, Sneaking (detection ×0.55), FlashlightOn, Rain (+tiredness), Trait effects, Difficulty multipliers, Plot Armor (HP floor 5).

**Abilities:** Attack (melee/ranged, cost = weapon AP), Move (1 AP/tile), Reload, UseItem, Flee, TalkDown, Takedown, OpeningShot, Search, Lockpick, Pry, Sneak, ToggleFlashlight.
Hit and damage go through `UTLLHitChanceExecution` / `UTLLDamageExecution` implementing Systems Spec §7 exactly, so unit tests can compare against the web game.

**Gameplay Tags:** see `Config/DefaultGameplayTags.ini` (State.*, Effect.*, Damage.*, Enemy.Kind.*, Item.Type.*, Setting.*, Event.*).

## 5. Exploration and the world

- **Location = one World Partition map or a set of Level Instances** per visual theme; the lane is placed along +X.
- **Zones** (`DT_Zones`) are volumes along the lane with loot table and enemy chance.
- **Buildings** are Level Instance blueprints (`BP_Building_House`, `_Office`, `_Church`…) with floors → rooms built from `ROOM_PLAN`/`ROOM_FURNITURE` (in `gamedata_full.json`). Furniture with `SEARCHABLE` becomes a container actor.
- **Procedural layout:** seeded `FRandomStream` per run + location id (same as the web game: persistent unless `bRandomLayout`). Persist looted/killed state in the save (per location: container ids looted, encounters killed, ground items taken).
- **Containers:** `ATLLContainer` with loot rolled on first open (so save files stay small), lock state, search time; interaction through a common `ITLLInteractable` interface (E / gamepad A).
- **Navigation:** NavMesh on the lane for AI; companions use the same; doors/stairs as NavLinks.

## 6. Stealth and AI

- **Perception:** AI Perception (sight with cone + hearing) for raw senses, then a custom `UTLLAwarenessComponent` that turns stimuli into the 0→1 awareness meter with the exact rates in Systems Spec §6 (so tuning matches).
- **Light-aware detection (improvement):** sample the light level at the player (Lumen scene lighting or light-volume probes) instead of the global night factor; flashlight cone and barrels become real stealth tools.
- **StateTree** per enemy archetype: Patrol → Suspicious (look) → Investigate (noise point) → Return → Alert (hand off to combat). Machines: Scan state with a visible red cone light.
- **Noise:** `UTLLNoiseSubsystem::MakeNoise(Location, Radius, Loudness)` — footsteps (anim notifies), prying, gunfire, breaking things.
- **Companion:** StateTree: Follow, SearchNearbyContainer (Smart Objects), CallOut, Combat.
- **Combat AI:** utility scoring per turn (move into reach vs. attack vs. reposition vs. flee when low), still respecting AP and reach.

## 7. Combat implementation

- Combat happens **in place** in the level. On start: freeze exploration, snap participants to the tile line, show tiles/AP UI, intro banner (YOUR TURN / AMBUSH / CAUGHT BY SURPRISE).
- `UTLLCombatSubsystem` owns: participants, initiative, current actor, AP, tile occupancy, resolution queue (for animation timing), log.
- Actions are GAS abilities; their `CanActivate` checks AP, reach (tiles), ammo, line of sight.
- Presentation: Motion Matching or a small anim set per weapon class; hit reactions, death ragdolls/anims, blood/sparks Niagara, damage numbers (toggleable).

## 8. Shelter

- Rooms as sub-levels (`BP_ShelterRoom_<Id>`) with build/upgrade states (unbuilt rubble → level 1/2/3 meshes).
- Tasks via **Smart Objects**: beds (sleep), stove (cook), workbench (craft), garden beds, mop/broom points per room (clean), Lily's play spot. Assigning a task claims a slot; the character walks there; progress ticks on the game clock only while working at the slot (matches "cleaning counts once they arrive").
- Chores, garden, raids and missions are shelter subsystems driven by `OnHour` / `OnNewDay`.
- Status tags become **world-space widgets** above rooms, clickable/selectable with the gamepad.

## 9. Saving

`UTLLSaveGame` (versioned) contains: profile, run id, settings, time, parent/child/survivors/dog state (attributes, effects, inventory, equipment), shelter (rooms, upgrades, storage, chores, garden), world (unlocked/visited locations, per-location persistence), traders (stock, trust, jobs), story flags/queue, missions, suspicion, weather, RNG seed.
- Slots per profile: `Manual`, `Morning` (autosave). Iron Man deletes both on death.
- Async save on the morning transition; never during combat.

## 10. Data pipeline

- Source of truth during the remake: the CSVs in `ue5_remake/Data` → DataTables (reimport keeps references).
- Long-term: move items, enemies and locations to **Primary Data Assets** (so they can hold meshes, icons, sounds) with the DataTables as the import source, or keep DataTables and add soft references (already stubbed in the row structs).
- Event outcomes (the JS `action` functions) become small Blueprint/StateTree "outcome" classes referenced from `DT_EventChoices.OutcomeClass`.
- Add an editor validator that checks every referenced item/enemy/location id exists.

## 11. Audio tech

- Music: one **MetaSounds** patch per song with a Quartz clock, reproducing the web engine (see Audio doc): instruments as MetaSound sub-patches, the generative sequencing in a C++/Blueprint "music director" that sets parameters per bar; cross-fades on state changes.
- Ambience: per-location MetaSound beds (wind, rain, distant machines), occlusion indoors.
- Submix with reverb send per space (street, interior, bunker).

## 12. Performance budgets (PC mid-range, 1080p60; Steam Deck 800p30)

- Lumen GI/reflections on PC, fallback to baked/Distance Field on Deck; Nanite for environment kits.
- Characters < 60k tris LOD0; ≤ 12 active AI per area; Niagara rain as GPU sprites with depth collision.
- Night scenes rely on few strong lights (flashlight, barrels): use light functions/IES, shadow-casting only where it matters.

## 13. Testing

- Automation tests for the formulas in Systems Spec (hit chance, damage, armor, awareness rates, skill effects, need decay, travel time) using the same inputs as the web game; the web game can be scripted (see `Tools/dump_gamedata.js` for how to drive it headless) to produce expected values.
- Functional tests: a day cycle, a combat to victory, nightfall outside, save/load/retry, Iron Man erase.
