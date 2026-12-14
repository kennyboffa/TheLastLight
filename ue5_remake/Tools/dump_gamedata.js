// dump_gamedata.js — Load the web game in headless Chromium and dump every data
// table (items, recipes, rooms, enemies, locations, loot, traders, events, ...)
// to one JSON file. Run from anywhere with Playwright installed:
//   cd <web game folder> && python3 -m http.server 8765 &
//   node dump_gamedata.js ../ue5_remake/Data/gamedata_full.json
// Then: python3 export_datatables.py ../ue5_remake/Data/gamedata_full.json ../ue5_remake/Data
const { chromium } = require('playwright');
const fs = require('fs');
(async () => { const b = await chromium.launch(); const p = await b.newPage(); const errs = []; p.on('pageerror', e => errs.push(e.message));
await p.goto(process.env.GAME_URL || 'http://localhost:8765/'); await p.waitForTimeout(1500);
const data = await p.evaluate(() => {
  const clean = o => JSON.parse(JSON.stringify(o, (k, v) => typeof v === 'function' ? '[fn]' : v));
  return {
    items: clean(ITEMS_DB), recipes: clean(RECIPES_DB), rooms: clean(ROOM_DEFS), upgrades: clean(UPGRADES_DB),
    enemies: clean(ENEMY_TEMPLATES), locations: clean(LOCATIONS_DB), loot: clean(LOOT_TABLES), bloot: clean(BUILDING_LOOT),
    encounters: clean(ENCOUNTER_GROUPS), traders: clean(TRADERS), jobspec: clean(JOB_SPEC), crops: clean(CROPS),
    weaponCombat: clean(WEAPON_COMBAT), apCost: clean(AP_COST), durability: clean(WEAPON_DURABILITY),
    events: EVENTS_DB.map(e => ({ id: e.id, title: e.title, text: e.text, areas: e.areas || null, hasCondition: !!e.condition,
      choices: (e.choices || []).map(c => ({ label: typeof c.label === 'function' ? '[dynamic] ' + c.label.toString().slice(0, 80) : c.label, kind: c.next ? 'branch' : c.reply ? 'reply' : 'action', reply: typeof c.reply === 'string' ? c.reply : null })) })),
    attrDescs: clean(ATTR_DESCS), skillDescs: clean(SKILL_DESCS), difficulties: clean(DIFFICULTIES), traits: typeof TRAITS !== 'undefined' ? clean(TRAITS) : null,
    worldPos: clean(WORLD_MAP_POS), cfg: clean(CFG), enemyArt: clean(ENEMY_ART),
    globals: Object.keys(window).filter(k => /^[A-Z_]{4,}$/.test(k)),
  };
});
const d = await p.evaluate(() => {
  const clean = o => JSON.parse(JSON.stringify(o, (k, v) => typeof v === 'function' ? '[fn]' : v));
  const ev = e => ({ id: e.id, title: e.title, text: typeof e.text === 'string' ? e.text : '[dynamic]', choices: (e.choices || []).map(c => typeof c.label === 'function' ? '[dynamic]' : c.label) });
  return { traits: clean(TRAITS_DB), dialogue: DIALOGUE_DB.map(ev), story: STORY_DB.map(ev), setting: clean(LOCATION_SETTING), intro: clean(INTRO_LINES),
    personalities: clean(_PERSONALITIES), roomPlan: clean(ROOM_PLAN), roomFurniture: clean(ROOM_FURNITURE), floorWidth: clean(FLOOR_WIDTH), equipSlots: clean(EQUIP_SLOTS),
    ccOpts: clean(CC_OPTS), help: clean(HELP_SECTIONS), enemyWeapons: clean(ENEMY_WEAPONS), cookMap: clean(COOK_MAP), roomGrid: clean(ROOM_GRID), ctrl: clean(CTRL_BUTTONS) };
});
Object.assign(data, d);
fs.writeFileSync(process.argv[2] || 'gamedata.json', JSON.stringify(data, null, 1));
console.log(Object.fromEntries(Object.entries(data).map(([k, v]) => [k, Array.isArray(v) ? v.length : (v && typeof v === 'object' ? Object.keys(v).length : v)])), errs);
await b.close(); })();
