# The Last Light — UI, UX and Menus (UE5 Remake)

Built with **CommonUI** (input routing, focus, controller navigation, action bars) and UMG with view models.
Every screen works with mouse, keyboard and gamepad; every action shows its current input glyph.
Current-game references for each screen are in `Reference/Screenshots/`.

## 1. Screen flow

```
Boot → Title ─┬─ Continue (last profile's save)
              ├─ New Game → Character Creation (5 steps) → Intro → Shelter (Day 1)
              ├─ Load Game → profile → manual save / morning autosave
              ├─ Profiles (create / rename / delete)
              ├─ Settings
              └─ Quit

Shelter ⇄ World Map → Travel → Explore (street) ⇄ Building interiors
                                  ├─ Combat (in place)
                                  ├─ Loot window · Trade · Dialogue/Events
                                  └─ Leave area: Go home / Go somewhere else / Stay
Day transition (fade, "Day N", time) ─ Game Over (retry this morning / load / main menu) ─ Win (the Hollow)
```

## 2. Screens

### Title
Logo over a slow shot of the city at dusk; menu: Continue, New Game, Load Game, Profiles, Settings, Quit. Profile name shown.

### Character creation (5 steps, keep the structure — `02/03_char_create_*.png`)
1. **Difficulty & run options:** Easy / Normal / Hard (with effects listed) + toggles **Iron Man** and **Plot Armor** with their rules written out.
2. **Identity:** name, father/mother, appearance variants (new).
3. **Attributes:** 2 points over STR/AGI/PER/INT/CHA (5 base); each shows what it affects (DT_Attributes).
4. **Trait:** pick 1 of 7, upside and downside shown.
5. **Skills:** 5 points over 8 skills (DT_Skills).
Preview of the character on the right, updating live. "Begin" plays the intro text (DT_IntroLines).

### Shelter HUD (`04_shelter.png`)
- Cutaway view of the bunker. Click/select a character → **character panel**: needs, status (bleeding, infected, wounded), current task with progress, actions:
  Sleep, Eat, Drink, Clean the shelter, Play with Lily (parent), Explore… (parent), Send on mission / Explore together (survivors), Treat illness (Lily), Character sheet.
- Click/select a room → **room panel**: level, description, build/upgrade cost and time, Clean room.
- **Status tags** float above rooms/objects (needs cleaning / filthy / empty bucket / harvest / water plants / repair weapon); selecting one acts on it.
- Side panel: day/time, parent and Lily stats, survivors (compact rows when many), dog, supplies (food/water counts), AI suspicion meter.
- Action bar: Explore, Craft, Storage, Cook, Sleep, Play, Journal, End Day, Save, Load, Settings; time speed ×1/×2/×4.
- Menus: Crafting (recipes + upgrades, quantity, real time shown), Storage (move all, give to person), Cooking, Garden, Journal (log, notes, help), Character sheet (attributes, skills with hover descriptions, level-up points).

### World map (`07_world_map.png`)
Fog of war; known places with difficulty colour, travel time from where you are, "NEW" and "JOB" markers;
selecting a place shows its description, danger and setting tags; departure time and arrival time shown; bicycle halves time.
Animated travel line with the clock running.

### Pack screen (`08_pack_equipment.png`)
Before leaving: equipment doll (Hands, Light, Chest, Legs, Back) for the parent and the companion (tabs), bag vs. storage lists,
carry weight, pick a companion.

### Exploration HUD (`09/10_explore_*.png`)
Top-left: location and zone, need bars, message log, active jobs (max 2). Top-right: clock, Inventory, Light (with battery time), Sneak.
Bottom: carry weight, contextual prompt ("[E] Search crate", "[E] Pick lock 63 %", "[E] Takedown", "[E] Enter The Rectory").
Enemies: vision cone, "?" awareness meter, "!" when spotted. Tips appear the first time a mechanic matters (stealth, night, combat…).

### Combat HUD (`11_combat.png`)
Action bar: AP pips, move ◀ ▶ (1 AP), End turn, Attack (hit % and reach, or "Too far (n)"), Reload, Target cycle, Item, Flee (with "n tiles more" hint), Talk (speech %).
Combat log, enemy names + HP bars + bleeding icons, intro banner (YOUR TURN / AMBUSH / CAUGHT BY SURPRISE / TAKEDOWN), turn indicator.
**Remake:** hover/select a tile to preview path and AP cost; hover an enemy to see hit %, damage range and their intent (next action).

### Loot window
Two lists (container ↔ bag), take one/all, weight check, item tooltips.

### Dialogue & events (`12_dialogue_trader.png`, `15_event.png`)
Title, body text, numbered choices; replies appear in place (asked questions dimmed ✓); branches open sub-choices with Back.
Skill checks show the chance in the label: "Talk them out of it [Speech 42 %]".
**Remake:** portraits, voiced lines for Lily and traders, a typewriter reveal with skip.

### Trade (`13_trade.png`)
Their goods (price) ↔ your bag (worth), basket on both sides, totals, "Fair deal / Need n more", Deal / Clear / Done; the markup and today's haggle discount are shown.

### Day transition, Game Over, Win
Fade to black, "Day N", time, late-return message in red when relevant.
Game Over: reason, days survived, Retry from this morning (if allowed), Load, Main Menu; Iron Man notice.

## 3. Settings

Display (resolution, window mode, render scale, brightness), Graphics presets, **UI scale** and **Large text**, Subtitles,
Audio (master, music, SFX, UI clicks, mute), Controls (rebinding via Enhanced Input), Gameplay (auto-feed, combat damage numbers,
tutorial tips, VHS/CRT filter), Accessibility (below), Language.

## 4. Controls (defaults)

| Action | Keyboard/Mouse | Gamepad |
|---|---|---|
| Move | A / D | Left stick |
| Interact / search / takedown | E | A |
| Sneak | C | B (toggle) |
| Flashlight | L | D-pad up |
| Open fire (unaware target) | F | RT |
| Inventory | I / Tab | Y |
| Map / leave area | M | View |
| Combat: attack / end turn / talk / item | Space / Enter / T / I | RT / Y / X / D-pad |
| Pause / menu | Esc | Menu |

## 5. Accessibility

Remappable controls, text size options, colour-blind-safe stat colours (shape + colour), subtitles with speaker names,
reduce flashing (lightning), screen shake toggle, combat speed, hold-to-toggle options, a "story" difficulty (Plot Armor + Easy).

## 6. UX principles

- Never hide a chance: every check shows its percentage.
- Time costs are always visible before committing (travel, crafting, building, cleaning, hunting).
- One-time contextual tips, collected in the Journal's Help tab.
- Warn before irreversible actions (attacking a trader, Iron Man death, leaving for the Hollow).
