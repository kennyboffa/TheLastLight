# The Last Light — Systems Specification

Exact rules and numbers from the web game (v0.70). Formulas use these names:
`STR AGI PER INT CHA` for attributes (1–10, start 5 + 2 points), skill levels `scav stealth expl bart speech lock melee guns` (1–10).
`clamp(x, lo, hi)`. Percentages are rolled with `chance(pct)`.
Every tuning number is also in `Data/DT_Balance.csv` so designers can change it without code.

---

## 1. Time

| Rule | Value |
|---|---|
| Clock speed | 1 real second = 4 game minutes (shelter can run ×2 or ×4) |
| Day | 06:00 → 23:00. At 23:00 the day ends automatically. |
| Last departure | No setting out after 17:00, or with stamina ≥ 70 % used (tiredness ≥ 70). |
| Night outside | If still exploring at 23:00 the screen fades out over the area; the parent returns next morning 08:00–11:00, **wounded**, HP × 0.65, tiredness +50; Lily +10 depression, −2 HP, tiredness 55. |
| Night factor | 0 from 07:00–19:00, 1 from 21:00–05:00, linear dusk 19–21 and dawn 05–07. Drives darkness, detection, music variant. |
| Overnight | 7 h of rest at 0.3× hunger/thirst; tiredness reset for whoever was home; morning autosave after the update. |

**Remake note:** at ×1 a day lasts ~4¼ real minutes, which feels rushed in 3D. Proposed: 1 real second = 1 game minute while exploring, ×4 fast-forward in the shelter, so a day is ~15–25 minutes (Improvements #P1).

## 2. Needs (per game hour)

Stored as 0–100 "bad" values internally (hunger, thirst, tiredness, depression); the UI shows them **inverted** as Food, Water, Stamina, Mood bars that drain. HP is shown as is.

| Need | Parent | Child (Lily) | Survivors |
|---|---|---|---|
| Hunger | +3.5 × difficulty × trait | +2.8 | +3.5 |
| Thirst | +5.0 × difficulty × trait | +4.0 | +5.0 |
| Tiredness idle / active | +1.5 / +6.0 (exploring or working); rain outside +3.6 | +0.9 | +1.5 / +6.0 |
| Sleep | −10 per hour; hunger/thirst at 0.3× | same | same |
| Depression | +0.5 ambient | +4.0 alone (parent away or missing) × morale mult; −1.5 with parent | +0.5 × morale mult |
| Dog alive | parent −0.6 | Lily −1.5 | — |

- Hunger ≥ 80: −0.6 HP/h. Thirst ≥ 75: −0.9 HP/h. Infection: −0.4 HP/h (never below 1).
- Tiredness ≥ 92: the parent falls asleep. Exploring at 100: **collapse** → missing (§13).
- Difficulty multiplies need decay: Easy 0.7, Normal 1.0, Hard 1.4 (and suspicion 0.6 / 1.0 / 1.5).
- "Wounded" clears when HP ≥ 60 %.
- Auto needs in the shelter: anyone at tiredness ≥ 80 goes to sleep; hunger ≥ 78 eats from storage (if Auto Feed is on).
- Survivors with depression ≥ 88 may leave (event "Goodbye", speech/charisma check to keep them).

Starting values: parent 35 HP, Lily 20 HP.

## 3. Character progression

- **XP to next level:** `floor(100 × 1.4^(level−1))` (100, 140, 196, 274…). XP × trait (Fast Learner 1.2, Slow Learner 0.8) × `clamp(1 + (INT−5)×0.04, 0.8, 1.2)`.
- **Level up:** +5 max HP (and +5 HP), +1 to an attribute (cycles STR → AGI → PER → INT → CHA), +2 skill points
  (Fast Learner/Lucky 1, Slow Learner 3) + INT bonus (INT ≥ 6: +1, INT ≥ 8: +2). Skills cap at 10.
- **XP sources:** each item found +2, crafting +15, building +25, cooking +10, playing with Lily +8 (Lily +5), trade +5,
  job done +25, lock picked +6, takedown +8, talked down 10 + 5/enemy, harvest +10, cleaning +4/room, survivors +5/day.
- **Character creation:** difficulty + Iron Man / Plot Armor → name & gender → 2 attribute points → 1 trait (7, see DT_Traits) → 5 skill points.

## 4. Attributes and skills — what each does

| Stat | Effects (formulas) |
|---|---|
| STR | Carry kg = `12 + STR×1.5 + backpack`. Melee damage `+floor((STR−4)/2)`. Fists `1+STR/3 … 2+STR/2`. Takedown `+max(0,STR−5)×2`. |
| AGI | Walk speed `×(1+(AGI−5)×0.03)`. Initiative (higher AGI acts first). Hit `+AGI`. Enemy hit chance `−AGI`. Flee `+AGI×6`. Sneak ambush `+AGI×2`. Lockpick `+(AGI−5)×2`. |
| PER | Aim `+(PER−5)×3` with guns, `×1` melee. Hidden find `clamp((PER−4)×4, 0, 28)` % per search. Lockpick `+(PER−5)×2`. Hunting odds. |
| INT | Search time, crafting and building time `×clamp(1−(INT−5)×0.05, 0.75, 1.2)`, XP mult, bonus skill points. |
| CHA | Trader markup `−(CHA−5)×0.06`, haggle `+(CHA−5)×4`, talk down `+(CHA−5)×3`, morale: others' mood loss `×clamp(1−(CHA−5)×0.06, 0.7, 1.25)`. |
| Scavenging | Search time `×clamp(1.12 − scav×0.06 − (INT−5)×0.03, 0.45, 1.25)`. Extra item: each found item has `min(45,(scav−1)×5)` % to come with one more. |
| Stealth | Detection range `×(1 − min(0.3,(stealth−1)×0.035))`. Ambush `25+stealth×12+AGI×2` (Hard −10). Takedown `+stealth×2`. Flee `+stealth×4`. Hunting. |
| Exploration | Travel time `×clamp(1.03−expl×0.03, 0.76, 1)`. Stamina while out `×clamp(1.04−expl×0.04, 0.7, 1)`. Missing-parent survival `+expl×3`. Hunting. |
| Bartering | Markup `3 − (bart−1)×0.12 …` (min 1.8). Traders pay `×clamp(1+(bart−1)×0.05, 1, 1.45)`. |
| Speech | Talk down `+speech×7`. Haggle `15+speech×8+(CHA−5)×4` (5–90 %). Event checks `base+speech×8+(CHA−5)×4` (5–92 %). |
| Lockpick | `clamp(15 + lock×12 + (AGI−5)×2 + (PER−5)×2, 5, 95)` %. |
| Melee / Firearms | Hit chance `+skill×4` with that weapon class. Opening shot bonus `10+min(30, guns×4)`. |

Traits (DT_Traits): Slow Metabolism, Fast Healer, Fast Learner, Slow Learner, Lucky (+10 % extra items), Meticulous (+30 % items, searches 1.5× longer), Night Owl (+20 % items and +20 % damage at night, −10 % by day; tires 0.6× at night, 1.25× by day).

## 5. Exploration

- **Travel:** minutes = `max(20, round(distance_on_map / 2.2 / 5) × 5)`, ÷2 with a bicycle (min 10), × exploration mult. Time passes during travel.
  Map positions in `DT_WorldMap.csv`. You can leave an area to go home **or** to another location (times from where you are).
- **Areas:** a street of zones (`DT_Zones`), each with a loot table and an enemy chance. Buildings (`DT_Buildings`) have 1–3 floors; floor plans split floors into rooms (kitchen, bathroom, office…) with themed furniture; some furniture is searchable.
- **Persistence:** non-random locations are generated from a per-run seed and remember what was looted/killed; Forest, Factory and Village re-roll each visit.
- **Loot amount:** every rolled unit survives with the difficulty's find chance: Easy 65 %, Normal 52 %, Hard 42 %. 25–35 % of containers are already empty. Only ~15 % of zone loot lies on the ground; the rest is in buildings.
- **Searching:** containers take 1.5–4 s × search mult (Meticulous 1.5×); moving cancels. Bodies are searched instantly. Area maps found in buildings unlock locations.
- **Locked containers:** 24 % of lockers, cabinets and chests. Hold two loot rolls and are never empty. Pick (5 game min per try, 3 failures jam it) or pry with a crowbar (always works, −1 crowbar durability, loud noise 420 px).
- **Random events:** at most 2 per day, ≥ 2 h apart, only events whose `Settings` match the location (Wild, Rural, Urban, Industrial).
- **Hunting** (Forest): 1 hour; odds `clamp(10 + stealth×6 + expl×4 + PER×2, 15, 85)` %; 1–(2+skill/30) raw meat.
- **Companion:** follows 22 px behind, every 2.5 s picks a container 30–150 px away and searches it, calls out enemies within 1.5× detect range, fights on their own in combat.

## 6. Stealth

- **Detection range (px)** = `max(2, max(4, enemy DetectTiles) × k) × 40` with `k = (1 − min(0.3, (stealth−1)×0.035)) × detectMult`;
  detectMult = 0.55 sneaking, ×1.35 with flashlight on outdoors at night.
- **Sight range** = detection × 1.2; outdoors in the dark without light × (1 − 0.35 × night); indoors without light × 0.85; rain × 0.9, storm × 0.75; machines × 1.1.
- **Vision:** humans and machines see in a cone in the direction they face; behind them they only notice you within 0.9 tiles if you're not sneaking. Animals smell all around.
- **Awareness** 0→1 per group: while seen, `+ (0.35 + 2.4 × s²)` per second where `s = 0.15 + 0.85 × (1 − d/R)`; × 0.6 sneaking, × 0.7 standing still, × 1.4 if already suspicious. Decays 0.22/s unseen.
  ≥ 0.3 = "?" (stops, turns to look, investigates); 1.0 = "!" → combat starts.
- **Patrol:** walk ±90 px (outdoors) / ±50 px (indoors) around their post at 16 px/s (machines 24, animals 22), pause 1.5–3.5 s and turn.
- **Noise:** footsteps when not sneaking: 75 px radius (95 indoors), +0.04 awareness; none outdoors during storms. Prying: 420 px, +0.45. Gunfire in combat pulls every group within 520 px into the fight. Noise makes groups walk to the spot, look around 3 times, then return.
- **Takedown** (E): within 46 px behind an unaware group (awareness < 0.3, facing away). Damage `10 + stealth×2 + max(0,STR−5)×2` (+6 with a gun, +8 with a blade). A blade (knife, machete, axe, spear) **kills** any non-boss, non-machine with max HP ≤ 30. Machines take × 0.6. Starts combat with the target already hurt and you acting first (+25 % to hit).
- **Opening shot** (F with a loaded gun): shoot an unaware group in range; you act first with `+10+min(30, guns×4)` % to hit.

## 7. Combat (turn-based, on a line of 40 px tiles)

**Start**
- Distance: 4–8 tiles depending on the enemy's detect range.
- Sneaking: ambush roll `clamp(25 + stealth×12 + AGI×2 − (Hard?10:0), 10, 95)` → first strike with `+10+min(30, stealth×4)` %; on fail, surprise roll `clamp(45 − stealth×8, 0, 40)`.
- Not sneaking: 15 % chance to be surprised. Surprised: enemies act first and hit +2 harder that round.
- Otherwise the side with the higher AGI acts first (ties to the player).

**Action points**
- Player: 4 AP per turn. Move 1 tile = 1 AP. Use item 1, reload 2, flee 2, talk 2, attack = weapon AP (`DT_Items.AttackAP`: fists/knife/pipe/spear/pistol 2; axe/machete/bat/crowbar/shotgun/rifle 3).
- Enemies: `2 + floor(AGI/3)` AP, spent on moving into reach and attacking.
- Reach (`RangeTiles`): melee 1, spear 2, shotgun 4, pistol 6, rifle 10.

**Player hit chance** (clamped 10–90 %)
```
weapon:  accuracy × 0.9 + skill × 4      (skill = firearms for guns, melee otherwise)
no weapon: 60 + melee × 4
+ AGI  + (PER−5)×(gun?3:1)  − target AGI × 2
− 10 at night (unless Night Owl)   + ambush bonus
guns: beyond half reach, −6 per extra tile
```
**Damage:** weapon `DamageMin…DamageMax` (+ STR bonus for melee), Night Owl ×1.2 at night / ×0.9 by day. Guns use one round from the magazine.
**Enemy hit chance:** `clamp(accuracy − player AGI, 10, 90)`; companions `clamp(accuracy − 5, 10, 90)`.
**Armor:** chest + legs armor (vest uses `BallisticArmor` vs. gunfire). Blocks `floor(armor)` + 1 more with probability `armor mod 1`; a hit always does ≥ 1.
**On being hit:** 5 % infection; bleeding chance 30 % from blades, bullets and animals, 12 % from blunt weapons; HP < 35 % = wounded.
**Bleeding:** in combat 1–3 HP per round (player and enemies); outside combat 2 HP per game hour until a bandage or medkit.
**Weapon durability:** melee weapons lose 1 per swing (`Durability`: knife 40, machete 45, crowbar 70, pipe 50, bat 35, spear 30, axe 60) and break at 0; repair at the workshop (2 metal, tools).
**Flee:** needs ≥ 3 tiles from every enemy and 2 AP; `30 + AGI×6 + stealth×4` %. Survivors keep their HP and stay on the map.
**Talk down** (humans only, not traders): 2 AP,
`8 + speech×7 + (CHA−5)×3 − 8×(enemies−1) − 15 cultists − 20 boss + 15 if any enemy < 50 % HP + 10 if one is dead + 8 companion standing + 6 holding a gun − 15 per failed try`, clamped 5–85 %. Success: they leave for good.
**Companion:** acts after the player; walks into reach, attacks with their weapon (uses your spare ammo), bandages a bleeding parent; skips first aid if the parent is down.
**Victory:** bodies stay with loot (search with E). Enemy kills change suspicion (`SuspicionOnKill`, machines negative).

**Death rules**
- Normal: parent at 0 HP = game over (retry this morning unless Iron Man). A companion at 0 HP dies; their gear drops on the ground; parent −25 mood, Lily −15.
- **Plot Armor:** companions faint and get up with 5 HP after the fight; the parent faints instead of dying while a companion stands, and wakes with 5 HP if they win; bleeding never goes below 5 HP; a missing parent always returns.
- **Iron Man:** death erases the profile's save and morning autosave; no retry.

## 8. Items and equipment

97 items in `DT_Items.csv` (food 17, materials 16, notes 13, weapons 10, clothing 9, blueprints 7, misc 9, medicine 5, water 3, ammo 3, backpacks 3, light 1, quest 1).
- Equipment slots: Hands (weapon), Light (flashlight), Chest, Legs, Back (backpack). Companions: weapon, chest, legs.
- Flashlight: needs batteries (charge drains per game minute when on); wider view and a beam, but makes you visible outdoors at night.
- Food can need cooking (raw meat: sickness risk). Cooking at the campfire: raw meat, canned soup/beans, potatoes (`DT_Cooking`).
- Notes have readable text; blueprints unlock recipes; area maps unlock locations.

## 9. Crafting and building

- Recipes (`DT_Recipes`): crafted by the parent or a survivor as a timed task. Time = `CraftHours × batches × INT mult × (workshop level ≥ 2 ? 0.85 : 1)`. Some need the workshop, tools (consumes a tool charge) or a blueprint.
- Rooms (`DT_ShelterRooms`): build cost, hours, noise (suspicion +noise × 0.3 on completion), 3 levels with their own costs and effects (storage +40/+30/+50 kg, crafting 15 % faster, better sleep, faster healing, suspicion −15 %/−30 %).
- Upgrades (`DT_ShelterUpgrades`): water filter, campfire/stove, rain catcher (+1 clean water per hour of rain), generator (+0.2 suspicion/h), radio dampener (−0.12 suspicion/h), defense barrier, beds 2 and 3 (more survivors), rubble garden.
- Unfinished tasks carry over to the next day.

## 10. Shelter life

**Chores**
- A room is dirty after 2 days without cleaning, filthy after 4 (unbuilt rooms never get dirty).
- Mood: everyone home loses `0.12 × dirt level` per room per hour, +0.3/h if the toilet bucket is due.
- Each night: 4 % per filthy room + 8 % if the bucket is ≥ 3 days overdue that Lily or the parent gets infected.
- Clean: 30 min per room once the cleaner arrives; they walk room to room (along rows; the ladder shaft is in the left column), then home. Cleaning the main room empties the bucket. Rooms cleaned in the last 12 h are skipped.

**Garden** (Rubble Garden upgrade: 3 beds on the surface)
- Crops (`DT_Crops`): potatoes 5 days (3–5), beans 4 days (3–4), herbs 3 days (2–3).
- Each night a watered bed (water ≥ 0.3) grows `1/days` (×1.1 clear, ×0.95 rain); water −0.55 (clear) / −0.4 per day. Dry: 2 dry days kill the crop.
- Rain sets every bed to full water. Dirty water works for watering. Pests: 10 % per bed per night (3 % with the dog) −0.25 growth.
- Each planted bed: +0.4 suspicion per day. Harvest 45 % chance to keep a seed; harvest lifts mood (parent −4, Lily −6 depression).

**Dog:** −1.5 Lily depression/h, −0.6 parent; hunger +4/h; starves at ≥ 90 hunger (dies: Lily +30, parent +20 depression).

**Survivors:** max set by beds. Missions: pick a random location, gone 8 h – 3 days; injury chance `10 + 5×difficulty`, lost `1 + difficulty` %; bring back loot from up to 3 zones.

## 11. AI suspicion and raids

- Passive: `+0.15/h × difficulty`; generator +0.2/h; radio dampener −0.12/h; security room −0.08/h; building noise; garden beds; returning from exploring +2–5; killing machines lowers it.
- 100 = game over (the AI finds you).
- **Raids:** from day 4, at suspicion ≥ 35, each morning `clamp((susp−30)×1.2 − defense×6, 0, 45)` % to schedule a raid between 10:00 and 18:00 (when the parent is home).
  Defense = security room level + barrier level; each point wounds every attacker by 4 HP.
  Attackers: `2 + floor(day/10)` (max 5) raiders (armed raider from day 8) — or drones (patrol robot from day 15) when suspicion ≥ 70 (40 %).
  Fight at the hatch (normal combat) or hide (lose supplies). Winning: −10 suspicion and their loot. Talking them down: −4.

## 12. Traders, jobs and trust

- Traders sell at `markup` × value: base 3×, lowered by bartering and charisma (min 1.8×), × `(1 − trust×0.0025)` (up to 25 % off), −15 % for the day after a successful haggle (once per day), never below 1.5×. They buy at value × sell mult.
- Stock re-rolls every 3 days from `DT_TraderStock`; at trust ≥ 40 two premium items join (`PremiumStock`).
- Traders can be attacked (tough, armored); if killed they're gone for good and drop their gear and stock.
- **Jobs** (one at a time per trader, deadline 4–6 days):
  - Fetch (45 %): bring N of an item (`DT_TraderFetchJobs`); pays goods worth `value×1.7+20`; trust +12.
  - Clear (30 %): kill 2–3 human enemies at a named location; pays `90 × JobPayMultiplier`; trust +20.
  - Courier (25 %): recover a sealed package at a location (guarded by 2 raiders); pays `75 × mult`; trust +18.
  - Missed deadline: trust −10 (min −30). Rewards never include the requested item.

## 13. Parent missing

- Collapsing from exhaustion outside → missing for 6–16 game hours; not in the shelter, can't be given tasks, doesn't eat; Lily counts as alone.
- When the time is up: survives with `clamp(12 + expl×3 + HP%×15 − 10 bleeding − 5 wounded, 8, 40)` % (Plot Armor: always) and comes home exhausted, hungry, often wounded; otherwise **game over**.

## 14. Weather and light

- Clear/cloudy cycle every 3–8 game hours (55 % clear). Rain spells on scheduled days for a set number of hours; a rainy day is a storm when `(day×7+3) mod 5 < 2`.
- Rain: +60 % tiredness outside, waters the garden, fills the rain catcher, cuts enemy sight. Storm: heavier rain, lightning, thunder masks footsteps.
- Lights: flashlight beam, burning barrels (warm, flickering), drones' red scan lights, trader lanterns; cold moonlight grade at night.

## 15. Saving

- Manual save/load per profile; profiles in the main menu.
- Morning autosave after the overnight update, tagged with a run id; on death "retry from this morning" loads it (same run only).
- Iron Man erases both on death.

## 16. Story triggers

- Day 1 opening, first trip out, first room built, first time wounded, first late return, week one (day 7), "are there others?" (day ≥ 6), dog available (day ≥ 10).
- **Day 15:** Lily falls sick. Each day she takes a painkiller or antibiotics from storage or loses 3 HP. Day 20: worsening beat.
- **Antiviral:** 40 % per container in the hospital while Lily is sick → treat her → cured → "Time to Leave" → win.
