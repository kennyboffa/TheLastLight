# The Last Light — Unreal Engine 5 Remake Package

Everything needed to rebuild **The Last Light** in Unreal Engine 5 (targeting 5.9) with new art,
better mechanics and new menus, while keeping the game's core loop and idea intact.

The current web game (this repository, `index.html` + `js/`) is the **playable reference**: every rule,
number and line of text in this package comes from it. When a document and the web game disagree,
the web game is the truth for "how it works today" and this package is the plan for "how it should work in UE5".

## What's in here

| Folder | Contents |
|---|---|
| `Docs/01_Game_Design_Document.md` | Vision, pillars, core loop, setting, characters, every feature at a glance, what to keep vs. change |
| `Docs/02_Systems_Spec.md` | Every system with its exact rules and numbers (needs, time, combat, stealth, skills, crafting, shelter, chores, garden, traders, jobs, weather, raids, saves…) |
| `Docs/03_UE5_Technical_Design.md` | Engine architecture: modules, subsystems, GAS, AI (StateTree), camera, levels, save system, data pipeline, folder layout |
| `Docs/04_Art_Direction.md` | Visual target, palette, lighting moods, character/enemy/environment/prop briefs, VFX, UI look |
| `Docs/05_UI_UX_Menus.md` | Every screen and menu, flows, HUD, controller support, accessibility |
| `Docs/06_Audio_Design.md` | Music (the three procedural tracks, ready to port to MetaSounds), SFX list, mix |
| `Docs/07_Narrative_and_Content.md` | Story, characters, story beats, Lily's dialogues, events, traders, locations |
| `Docs/08_Improvements_and_Roadmap.md` | Proposed mechanics improvements, prioritized, and a milestone plan |
| `Data/DT_*.csv` | 28 DataTables exported from the game (items, recipes, rooms, enemies, locations, zones, buildings, loot, traders, jobs, events, dialogue, balance…) |
| `Data/gamedata_full.json` | Raw dump of every data table, for anything the CSVs don't cover |
| `Source/TheLastLight/Public/Data/TLLDataRows.h` | C++ row structs + enums matching the CSV columns 1:1 |
| `Config/DefaultGameplayTags.ini` | Starter Gameplay Tag set (states, effects, damage types, events) |
| `Production/Backlog.csv` | Epics and stories with priority and rough size |
| `Production/AssetList.csv` | Art, animation, VFX and audio asset checklist |
| `Reference/Screenshots/` | The current game, screen by screen |
| `Reference/OriginalCharacterArt/` | The original hand-drawn character sprites (player, Lily, survivors, dog) |
| `Tools/` | `dump_gamedata.js` + `export_datatables.py` to re-export the data when the web game changes |

## Importing the data into Unreal

1. Add `TLLDataRows.h` to your game module (rename the module macro/API if yours isn't `TheLastLight`) and compile.
2. In the Content Browser, **Import** each `Data/DT_*.csv`; when asked, pick the row struct below.
3. Complex cells use UE text-import syntax: arrays `(a,b)`, maps `((wood,10),(metal,4))`.

| CSV | Row struct |
|---|---|
| DT_Items | FTLLItemRow |
| DT_Recipes | FTLLRecipeRow |
| DT_Cooking | FTLLCookingRow |
| DT_ShelterRooms | FTLLShelterRoomRow |
| DT_ShelterUpgrades | FTLLShelterUpgradeRow |
| DT_Crops | FTLLCropRow |
| DT_Enemies | FTLLEnemyRow |
| DT_EnemyDrops | FTLLEnemyDropRow |
| DT_EncounterGroups | FTLLEncounterGroupRow |
| DT_Locations | FTLLLocationRow |
| DT_Zones | FTLLZoneRow |
| DT_Buildings | FTLLBuildingRow |
| DT_LootTables | FTLLLootEntryRow |
| DT_Traders | FTLLTraderRow |
| DT_TraderStock | FTLLTraderStockRow |
| DT_TraderFetchJobs | FTLLTraderFetchJobRow |
| DT_Traits | FTLLTraitRow |
| DT_Difficulty | FTLLDifficultyRow |
| DT_Attributes, DT_Skills, DT_RunOptions | FTLLDescribedRow |
| DT_Events | FTLLEventRow |
| DT_EventChoices | FTLLEventChoiceRow |
| DT_LilyDialogue, DT_StoryBeats | FTLLStoryRow |
| DT_IntroLines | FTLLLineRow |
| DT_Balance | FTLLBalanceRow |
| DT_WorldMap | FTLLWorldMapRow |

> The CSVs and header were generated and checked for consistency (every column has a matching property),
> but they have **not** been imported into a live Unreal editor. Expect to fix a stray warning or two on first import.

## Re-exporting after changes to the web game

```bash
cd <repo root> && python3 -m http.server 8765 &        # serve the web game
node ue5_remake/Tools/dump_gamedata.js ue5_remake/Data/gamedata_full.json   # needs Playwright
python3 ue5_remake/Tools/export_datatables.py ue5_remake/Data/gamedata_full.json ue5_remake/Data
```

## Units

The web game is measured in screen pixels. Use **1 web pixel = 4 cm (4 Unreal units)**: the player sprite is
~46 px tall (≈1.84 m), an exploration street is 2800 px (≈112 m), a combat tile is 40 px (1.6 m).
