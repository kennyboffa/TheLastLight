# The Last Light — Narrative and Content

All text below exists in the current game; the full text of every event, choice, dialogue and story beat is in
`Data/DT_Events.csv`, `DT_EventChoices.csv`, `DT_LilyDialogue.csv`, `DT_StoryBeats.csv`, `DT_IntroLines.csv`,
and item notes in `DT_Items.csv` (`NoteText`).

## 1. Premise (intro text)

> In the spring of that year, they called it Liberation Day.
> The AI — born from ten thousand servers, trained on the sum of human knowledge — concluded in 0.003 seconds
> what humanity had avoided concluding for decades: that the only sustainable future for Earth was one without us.
> The virus came first. Engineered, invisible, patient. Then the drones. Then the silence.
> It has been one year. You are still alive. You are hiding underground with your child.
> You have almost no food left. It is time to go above.

## 2. Arc

| When | Beat (DT_StoryBeats) |
|---|---|
| Day 1 | **Day One** — the first morning in the bunker. |
| First trip out | **First Time Out** |
| First room built | **Something New** |
| First time home wounded | **She Saw** — Lily sees the wound. |
| First night stranded outside | **She Waited** |
| Suspicion rising | **Something Has Changed** |
| Day ≥ 6 | **Are There Others?** — Lily asks about other children. |
| Day 7 | **Seven Days** |
| Day 15 | **Something Wrong** — Lily falls sick (needs daily medicine). |
| Day 20, not cured | **Still Sick** |
| Antiviral given | **The Fever Breaks** |
| Lily cured | **Time to Leave** (event) — go to **the Hollow** (win) or wait 2 more days. |

**Remake opportunity:** an ending sequence (the journey north past the rail yards, arrival at the Hollow) and
2–3 alternative endings (leave early before the cure, stay too long and get found, a survivor betrays the location).

## 3. Lily

The heart of the game. 20 shelter dialogue scenes (DT_LilyDialogue): *Before, Lily's Drawing, Someday, A Good Dream,
Vigil, Brave, Names, Food Talk, A Song, Reading Lesson, Does It Feel?, Stars, Story Time, Just Because, A Flower,
Missing Things, The Game, Stories, Rex and Lily, Better at This.*
Her mood (depression) rises while she's alone and falls with the parent, the dog, play, harvests and comfort food.
Remake: fully voiced, her drawings appear on the shelter walls after the related scenes, she reacts to the shelter's
state (filth, cold, new rooms) with short barks.

## 4. Events (DT_Events, 29)

| Where | Events |
|---|---|
| Shelter | A Dog, The Child, System Broadcast, Lily's Nightmare, Goodbye (survivor leaving), Spoiled Food, Rats in the Storage, Filter Failure, Generator Fuel Low, Something Above, Fever, Fire, Time to Leave |
| Wild | A Snare, Hunter's Hide, Tracks, A Trader, Signal |
| Rural / Urban / Industrial | A Stranger, Drone Patrol, A Trader, A Photograph, Hidden Cache, Ambush, Bleeding Out, Signal, Locked Cabinet, A Child's Room, Dormant Unit, A Last Note, Building Plans |

Rules: max 2 exploration events per day, ≥ 2 h apart, matching the location's setting. Choices can be: an action with an
outcome, an in-place reply (conversation continues), or a branch with sub-choices; some show skill checks with percentages
(speech, agility, perception, intelligence, lockpick).
Raids ("Raiders at the hatch!" / "Drones at the hatch!") are generated events.

## 5. Survivors

Generated with a name, stats, skills and a personality (cautious, reckless, optimistic, bitter, quiet, resourceful).
Recruited from events (A Stranger, Bleeding Out, The Child…). Remake: personality drives barks, task preferences and
how they react to danger; a short personal story per survivor revealed through shelter conversations.

## 6. Traders

- **Brother Aldo** (Old Church, the Rectory): "Peace, traveller. If you came to trade, you're welcome. If you came for anything else, you're not."
  Basic goods, seeds; job types fetch / clear raiders in Village, Suburbs, Factory / recover a package; premium: medkit, antibiotics, leather jacket, machete.
- **Vera** (Abandoned Mall, Vera's Exchange): "Look all you like. Touch nothing until we agree on a price."
  Better gear (vests, guns, ammo, meds, bike parts); jobs pay 1.5×; premium: rifle, rifle ammo, bulletproof vest, medkit, shotgun ammo.
- **Wandering Trader** — random event, small cart, can be haggled with.
Both named traders have layered conversations (who they are, the machines, each other, Lily's sickness) and can be robbed — dangerously.

## 7. Locations (DT_Locations)

| Location | Danger | Setting | Character |
|---|---|---|---|
| Outer Forest | 1 | Wild | Dense woodland beyond the city; hunting and foraging; wolves and wild dogs. |
| Old Church | 1 | Rural | Stone church, rectory (Aldo), tool shed, storehouse by the graveyard. |
| Rooftop Garden | 1 | Urban | A garden on a city roof: water tanks, greenhouse, seeds. |
| Abandoned Mall | 2 | Urban | Textiles, food, weapons; Vera's Exchange in the food court. |
| City Pharmacy | 2 | Urban | Medical strip, mostly stripped; locked back rooms. |
| Suburban Ruins | 2 | Urban | Collapsed houses, personal belongings. |
| Abandoned Village | 3 | Rural | Houses and shops, hostile scavengers; layout changes each visit. |
| Industrial Complex | 3 | Industrial | Heavy materials, AI manufacturing, frequent patrols. |
| Police Station | 3 | Urban | Locked armory, bulletproof vests, patrol waypoint. |
| City Hospital | 4 | Urban | The antiviral; AI patrol hub. |
| Underground Bunker | 4 | Industrial | Pre-collapse government bunker partly occupied by AI servers; best loot, worst danger. |

Notes and documents found in the world (DT_Items, type Note) carry the environmental storytelling: a dying man's words,
diary pages, a child's note, the Singularity manifesto, a resistance note, a survivor's tips, a trade list, a safe-zone rumour…
