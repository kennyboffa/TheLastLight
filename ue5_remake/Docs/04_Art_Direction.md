# The Last Light — Art Direction (UE5 Remake)

Reference images of the current game: `Reference/Screenshots/`. The original hand-drawn characters:
`Reference/OriginalCharacterArt/` — the remake's characters must still be recognisably these people.

## 1. Visual pillars

1. **Dark, but never muddy.** Most of the frame sits in deep, desaturated shadow; a few warm or cold lights
   carry the scene. Silhouettes stay readable at all times.
2. **Light is gameplay.** The flashlight beam, burning barrels, a trader's lantern, the red eye of a drone —
   every light source means something (safety, danger, being seen).
3. **Lived-in ruins.** Everything was once someone's home: toys, family photos, a coffee machine still running.
   Decay is quiet: dust, damp, rust, overgrowth — not gore.
4. **The bunker is warmth.** The shelter is the only place with warm, steady light. It visibly gets cosier
   as it's built up (rugs, Lily's drawings on the wall, the garden above) — and dirtier when neglected.

## 2. Palette

Taken from the current game (`CFG.C`), to keep the mood:

| Role | Hex | Use |
|---|---|---|
| Night / background | `#090910`, `#0d0d16` | sky at night, UI panels |
| Concrete & walls | `#282820`, `#1c1c16` | bunker, interiors |
| Ground & dirt | `#18180e`, `#22200e` | streets, earth |
| Metal | `#22242a`, `#30343c` | hatch, pipes, machines |
| Text (warm off-white) | `#c4c4b0`, bright `#e4e4cc` | UI |
| Warning amber | `#cc8830` | hunger, alerts, fire |
| Danger red | `#cc2828` | HP, enemies, drones' eyes |
| Good green | `#3aaa50` | success |
| Water blue | `#2878cc` | thirst |
| Mood violet | `#7040cc` | depression/mood |

Global grade: saturation around 65 % of natural (the web game desaturates the whole canvas), crushed blacks with a
slight blue lift at night, warm amber for fires/lamps, cold blue-grey for daylight overcast.

## 3. Lighting moods

| Time / place | Mood |
|---|---|
| Dawn (05–07) | Pale gold low sun through dust; the most hopeful frame of the day. |
| Day, clear | Flat overcast-white, soft shadows, haze in the distance. |
| Day, rain/storm | Dark grey, wet reflective ground (Lumen reflections), rain streaks, lightning flashes lighting the skyline. |
| Dusk (19–21) | Purple-orange sky, first fires lit. |
| Night | Near-black; moonlight cold grade; visibility comes from the flashlight cone, barrels and drones. |
| Interiors | Very dark; dust motes in the flashlight; windows as cold light shafts by day. |
| Shelter | Warm tungsten lamps, candle in the bedroom, stove glow; surface above lit by the outside time of day. |

## 4. Characters

Style: stylized realism (slightly elongated proportions, painted textures), readable at a small on-screen size
in a side view. Keep each character's **colour identity** from the original sprites.

| Character | Brief (from original art) |
|---|---|
| Parent (father) | Brown hair, grey T-shirt, dark brown trousers, worn boots. Practical, tired. Mother variant with the same outfit language. |
| Lily | Small girl, dark hair with a pink clip, magenta/pink top, black leggings. Must read as a child from far away. |
| Survivor 1 | Black spiky hair, red plaid shirt, camo trousers. |
| Survivor 2 | Blonde ponytail, green top, blue jeans. |
| Rex (dog) | Brown mixed-breed, scruffy, red collar. |
| Brother Aldo | Broad, fair-haired, patched work jacket, axe. |
| Vera | Police vest, shotgun across her knees, hard eyes. |

Enemies (keep the "same body, different people" readability of the current game):
| Enemy | Brief |
|---|---|
| Raider | Brown jacket, hood, red bandana; pipe/knife/bat. |
| Armed Raider | Grey tactical vest, cap; pistol. |
| Survivor bandit | Long brown coat, beanie, blue jeans; knife/crowbar. |
| Singularity cultist | Grey robe with red sash, shaved head with a painted mark; machete. |
| Raider Chief (boss) | Long dark coat, red beret, beard; shotgun. |
| Scout / Hunter drone | Small hovering surveillance drones, red eye/scan light; hunter is armed. |
| Patrol robot / Heavy patrol unit (boss) | Bipedal security robots; the heavy one is an armoured chassis. |
| Feral wolf / Wild dog | Lean, mangy; pack animals. |

**Animation list:** idle (breathing), walk, sneak (crouch idle + crouch walk), run (optional), search low (kneel, rummage),
search high (reach into shelf/locker), pick up, interact door/stairs, climb ladder, melee attacks per weapon class,
pistol/shotgun/rifle aim/fire/reload, hit react, knocked down/faint, death, takedown (attacker + victim pairs per weapon class),
talk gestures, sleep/lie down, eat/drink, craft at bench, sweep (broom), water plants, play with Lily (sit, draw), carry.
Lily: idle, walk, sit and draw, play, sleep, scared, sick in bed, hug.

## 5. Environments

Modular kits (Nanite), dressed per location (`DT_Locations` / `DT_Zones` / `DT_Buildings`):

| Kit | Used by |
|---|---|
| Forest (pines, dead trees, brush, hunting stand) | Outer Forest |
| Rural (wooden houses, fences, church, rectory, shed, storehouse) | Old Church, Abandoned Village |
| Suburb (houses, cars, gardens gone wild) | Suburban Ruins |
| Urban (apartment blocks, shops, mall, pharmacy, police station, rooftop garden) | Mall, Pharmacy, Police, Rooftop |
| Medical (wards, ICU, pharmacy shelves) | Hospital |
| Industrial (factory halls, machines, conveyors, rail yard) | Factory |
| Military bunker (blast doors, command room) | Underground Bunker |
| Shelter bunker (concrete, pipes, hatch) | Player shelter |

Set dressing for every kit: burning barrels, car wrecks, debris piles, bones, trash, paper scraps (animated),
crows on the ground and in the air, rats indoors, wind in bushes and trees.
Interiors use the room types from the floor plans: kitchen, bathroom, bedroom, living room, office, storage, classroom,
sacristy, vestry, crypt, ward, server room…

## 6. Props and items

Every item in `DT_Items.csv` needs an icon (inventory, 128×128) and most a world mesh (pickups, containers' contents
shown on search). Containers: crate, box, chest, locker, cabinet, shelf, bookshelf, bag, barrel, tent, body.
Shelter props per room and level (beds 1–3, workbench, stove, water jug and rain-catcher pipe, med cabinet, radio desk,
gun rack, sandbags, storage shelves, toilet bucket with a privacy sheet, garden beds on the surface).

## 7. VFX (Niagara)

Rain (two layers + splashes), storm lightning (sky flash + bolt), wind-blown paper, dust motes in light beams,
fire in barrels (flames, embers, smoke), blood spray and drips, sparks from machines, muzzle flashes and tracers,
breath in the cold at night (improvement), flies around the toilet bucket, broom dust, stink lines, garden growth stages.

## 8. UI look

- Dark translucent panels (`#0d0d16` at ~90 %), thin borders (`#333344`), warm off-white text, monospace-feeling
  but highly legible font (e.g. a humanist mono like JetBrains Mono / IBM Plex Mono, check licences).
- Stat colours as in the palette (HP red, food amber, water blue, stamina grey, mood violet).
- Diegetic where possible: the world map as a paper map, the journal as a notebook, Lily's drawings pinned up.
- Subtle CRT/VHS overlay as an **option** (the current game has it, toggleable).
