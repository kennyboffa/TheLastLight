#!/usr/bin/env python3
"""
export_datatables.py — Turn the web game's data dump (gamedata_full.json, made by
dump_gamedata.js) into CSV files laid out for Unreal Engine DataTable import.

    python3 export_datatables.py ../Data/gamedata_full.json ../Data

Every CSV's first column is the row name. Column names match the UPROPERTY names
of the row structs in Source/TheLastLight/Public/Data/TLLDataRows.h, so each file
imports into a DataTable of its struct (Content Browser > Import > pick the struct).

Complex cells use UE's text-import syntax:
  arrays  (a,b,c)
  maps    ((wood,10),(metal,4))
Enums are written as their UENUM value names (Food, Weapon, Human, ...).
"""
import csv, json, math, os, sys

src = sys.argv[1] if len(sys.argv) > 1 else 'gamedata_full.json'
out = sys.argv[2] if len(sys.argv) > 2 else '.'
d = json.load(open(src, encoding='utf-8'))
os.makedirs(out, exist_ok=True)


def write(name, header, rows):
    path = os.path.join(out, name)
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f, quoting=csv.QUOTE_MINIMAL)
        w.writerow(header)
        for r in rows:
            w.writerow(['' if v is None else v for v in r])
    print(f'{name:28s} {len(rows):4d} rows')


def b(v):  return 'True' if v else 'False'
def amap(m): return '(' + ','.join(f'({k},{v})' for k, v in (m or {}).items()) + ')'
def arr(a): return '(' + ','.join(str(x) for x in (a or [])) + ')'
def title(s): return ''.join(p.capitalize() for p in str(s).replace('-', '_').split('_'))


# ── Items ────────────────────────────────────────────────────────────────────
wc = d['weaponCombat']; dur = d['durability']
def slot_for(it):
    t = it['type']
    if t == 'weapon': return 'Hands'
    if t == 'light': return 'Light'
    if t == 'backpack': return 'Back'
    if t == 'clothing': return title(it.get('slot', 'chest'))
    return 'None'
rows = []
for k, it in d['items'].items():
    w = wc.get(k, {}) if it['type'] == 'weapon' else {}
    dmg = it.get('damage') or [0, 0]
    rows.append([k, it['name'], title(it['type']), it['weight'], it['value'], b(it.get('stackable')), it.get('desc', ''),
                 it.get('hunger', 0), it.get('thirst', 0), it.get('depression', 0), it.get('health', 0),
                 b(it.get('needsCooking')), b(it.get('clearsInfection')), b(it.get('curesLilySickness')),
                 slot_for(it), title(it['weaponType']) if it.get('weaponType') else 'None', dmg[0], dmg[1],
                 it.get('accuracy', 0), w.get('ap', 0), w.get('range', 0), dur.get(k, 0),
                 it.get('ammoType', ''), it.get('magazineSize', 0), it.get('uses', 0), it.get('carryBonus', 0),
                 it.get('armor', 0), it.get('ballistic', -1), it.get('childDeprBonus', 0),
                 (it.get('noteText') or '').replace('\r', ''), it.get('blueprintFor', ''), b(it.get('isMap'))])
write('DT_Items.csv', ['Name', 'DisplayName', 'ItemType', 'WeightKg', 'Value', 'bStackable', 'Description',
                       'HungerDelta', 'ThirstDelta', 'DepressionDelta', 'HealthDelta',
                       'bNeedsCooking', 'bClearsInfection', 'bCuresLilySickness',
                       'EquipSlot', 'WeaponType', 'DamageMin', 'DamageMax', 'Accuracy', 'AttackAP', 'RangeTiles', 'Durability',
                       'AmmoType', 'MagazineSize', 'Uses', 'CarryBonusKg', 'Armor', 'BallisticArmor', 'ChildMoodBonus',
                       'NoteText', 'BlueprintFor', 'bIsAreaMap'], rows)

# ── Recipes / cooking ────────────────────────────────────────────────────────
write('DT_Recipes.csv', ['Name', 'DisplayName', 'OutputItem', 'OutputQty', 'Cost', 'bNeedsWorkshop', 'bNeedsTools',
                         'bNeedsBlueprint', 'RequiresUpgrade', 'CraftHours', 'Special', 'Description'],
      [[r['id'], r['name'], r['output'], r['qty'], amap(r['cost']), b(r.get('needsWorkshop')), b(r.get('needsTools')),
        b(r.get('needsBlueprint')), r.get('requiresUpgrade', ''), r['craftTime'], r.get('special', ''), r['desc']] for r in d['recipes']])
write('DT_Cooking.csv', ['Name', 'InputItem', 'OutputItem'], [[f'cook_{k}', k, v] for k, v in d['cookMap'].items()])

# ── Shelter rooms & upgrades ─────────────────────────────────────────────────
rows = []
for k, r in d['rooms'].items():
    uc, ut, ud = r.get('upgradeCost') or [], r.get('upgradeTime') or [], r.get('upgradeDesc') or []
    g = lambda a, i: a[i] if len(a) > i and a[i] is not None else None
    rows.append([k, r['name'], r['col'], r['row'], r['desc'], amap(r.get('buildCost')), b(r.get('needsTools')),
                 r.get('buildNoise', 0), r.get('buildTime', 0), r.get('maxLevel', 1), r.get('effect', ''), r.get('storageBonus', 0),
                 amap(g(uc, 1)), g(ut, 1) or 0, g(ud, 1) or '', amap(g(uc, 2)), g(ut, 2) or 0, g(ud, 2) or ''])
write('DT_ShelterRooms.csv', ['Name', 'DisplayName', 'GridCol', 'GridRow', 'Description', 'BuildCost', 'bNeedsTools', 'BuildNoise',
                              'BuildHours', 'MaxLevel', 'Effect', 'StorageBonusKg', 'Level2Cost', 'Level2Hours', 'Level2Description',
                              'Level3Cost', 'Level3Hours', 'Level3Description'], rows)
write('DT_ShelterUpgrades.csv', ['Name', 'DisplayName', 'Description', 'BuildCost', 'bNeedsTools', 'BuildNoise', 'BuildHours',
                                 'RequiresRoom', 'UnlockFlag', 'Effect'],
      [[k, u['name'], u['desc'], amap(u['buildCost']), b(u.get('needsTools')), u.get('buildNoise', 0), u.get('buildTime', 0),
        u.get('requiresRoom') or '', u.get('key') or '', u.get('effect', '')] for k, u in d['upgrades'].items()])
write('DT_Crops.csv', ['Name', 'DisplayName', 'GrowDays', 'OutputItem', 'YieldMin', 'YieldMax', 'FlowerColor'],
      [[k, c['name'], c['days'], c['out'], c['yield'][0], c['yield'][1], c['flower']] for k, c in d['crops'].items()])

# ── Enemies & encounters ─────────────────────────────────────────────────────
write('DT_Enemies.csv', ['Name', 'DisplayName', 'Kind', 'MaxHP', 'Armor', 'Accuracy', 'Agility', 'DamageMin', 'DamageMax',
                         'DetectTiles', 'bRanged', 'RangeTiles', 'bBoss', 'SuspicionOnKill', 'VisualKey', 'HeldWeapons', 'Description'],
      [[k, e['name'], title(e['type']), e['maxHp'], e['armor'], e['accuracy'], e['agility'], e['damage'][0], e['damage'][1],
        e['detect'], b(e.get('isRanged')), e.get('rangeTiles', 1), b(e.get('isBoss')), (e.get('reward') or {}).get('suspicion', 0),
        e['sprite'], arr(d['enemyWeapons'].get(k, [])), e['desc']] for k, e in d['enemies'].items()])
write('DT_EnemyDrops.csv', ['Name', 'Enemy', 'Item', 'Min', 'Max'],
      [[f'{k}_{dr[0]}', k, dr[0], dr[1], dr[2]] for k, e in d['enemies'].items() for dr in e['drops']])
rows = []
for tier, groups in d['encounters'].items():
    for gi, g in enumerate(groups):
        for mi, m in enumerate(g):
            rows.append([f'{tier}_{gi}_{mi}', tier, gi, m[0], m[1], m[2]])
write('DT_EncounterGroups.csv', ['Name', 'Tier', 'GroupIndex', 'Enemy', 'MinCount', 'MaxCount'], rows)

# ── World: locations, zones, buildings, loot ─────────────────────────────────
pos = d['worldPos']
def travel(a, b_):
    (x1, y1), (x2, y2) = pos[a], pos[b_]
    return max(20, round(math.hypot(x2 - x1, y2 - y1) / 2.2 / 5) * 5)
write('DT_Locations.csv', ['Name', 'DisplayName', 'Description', 'Ambience', 'Difficulty', 'Setting', 'VisualTheme', 'bCanHunt',
                           'bRandomLayout', 'MapX', 'MapY', 'WalkMinutesFromShelter'],
      [[l['id'], l['name'], l['desc'], l['ambientDesc'], l['difficulty'], title(d['setting'].get(l['id'], 'urban')), l['bgTheme'],
        b(l.get('canHunt')), b(l.get('randomLayout')), pos.get(l['id'], [0, 0])[0], pos.get(l['id'], [0, 0])[1],
        travel('shelter', l['id']) if l['id'] in pos else 0] for l in d['locations']])
zr, br = [], []
for l in d['locations']:
    for z in l['zones']:
        zr.append([f"{l['id']}_{z['id']}", l['id'], z['name'], z['x'], z['w'], z['lootTable'], z['enemyChance'], z.get('huntChance', 0),
                   b(z.get('requiresLockpick'))])
        for bd in z.get('buildings', []):
            br.append([f"{l['id']}_{z['id']}_{bd['label'].replace(' ', '')}", l['id'], z['id'], bd['label'], bd['relX'], bd['numFloors'],
                       bd['theme'], bd.get('plan', ''), bd['lootQuality'], bd['enemyChance'], bd.get('bossChance', 0),
                       b(bd.get('isTent')), b(bd.get('required'))])
write('DT_Zones.csv', ['Name', 'Location', 'DisplayName', 'StartX', 'Width', 'LootTable', 'EnemyChancePct', 'HuntChancePct', 'bRequiresLockpick'], zr)
write('DT_Buildings.csv', ['Name', 'Location', 'Zone', 'Label', 'RelX', 'Floors', 'Theme', 'FloorPlan', 'LootQuality', 'EnemyChancePct',
                           'BossChancePct', 'bIsTent', 'bRequired'], br)
rows = []
for src_name, tables in (('Area', d['loot']), ('Building', d['bloot'])):
    for t, entries in tables.items():
        for i, e in enumerate(entries):
            rows.append([f'{t}_{i}', t, src_name, e[0], e[1], e[2], e[3] if len(e) > 3 else 100])
write('DT_LootTables.csv', ['Name', 'Table', 'TableKind', 'Item', 'Min', 'Max', 'AppearChancePct'], rows)

# ── Traders, stock, jobs ─────────────────────────────────────────────────────
rows = []
for k, t in d['traders'].items():
    e = t['enemy']; js = d['jobspec'].get(k, {})
    rows.append([k, t['name'], t.get('locId') or '', t.get('building') or '', t.get('weapon') or '', t.get('greet', ''), t.get('hostileGreet', ''),
                 e['maxHp'], e['armor'], e['accuracy'], e['agility'], e['damage'][0], e['damage'][1], b(e.get('isRanged')), e.get('rangeTiles', 1),
                 js.get('pay', 1), arr(js.get('premium')), arr(js.get('clearAt')), arr([g[0] for g in t.get('gear', [])])])
write('DT_Traders.csv', ['Name', 'DisplayName', 'Location', 'Building', 'Weapon', 'Greeting', 'HostileGreeting', 'MaxHP', 'Armor', 'Accuracy',
                         'Agility', 'DamageMin', 'DamageMax', 'bRanged', 'RangeTiles', 'JobPayMultiplier', 'PremiumStock', 'ClearJobLocations', 'DropsOnDeath'], rows)
write('DT_TraderStock.csv', ['Name', 'Trader', 'Item', 'Min', 'Max'],
      [[f'{k}_{p[0]}', k, p[0], p[1], p[2]] for k, t in d['traders'].items() for p in t['pool']])
write('DT_TraderFetchJobs.csv', ['Name', 'Trader', 'Item', 'MinQty', 'MaxQty'],
      [[f'{k}_{f[0]}', k, f[0], f[1], f[2]] for k, js in d['jobspec'].items() for f in js['fetch']])

# ── Character creation ───────────────────────────────────────────────────────
write('DT_Traits.csv', ['Name', 'DisplayName', 'Upside', 'Downside', 'Description'],
      [[t['id'], t['name'], t['pos'], t['neg'], t['desc']] for t in d['traits']])
write('DT_Difficulty.csv', ['Name', 'DisplayName', 'Description', 'StatDecayMult', 'SuspicionMult', 'UIColor'],
      [[k, v['label'], v['desc'], v['decayMult'], v['suspMult'], v['color']] for k, v in d['difficulties'].items()])
write('DT_Attributes.csv', ['Name', 'DisplayName', 'Effects'], [[k, title(k), v] for k, v in d['attrDescs'].items()])
write('DT_Skills.csv', ['Name', 'DisplayName', 'Effects'], [[k, title(k), v] for k, v in d['skillDescs'].items()])
write('DT_RunOptions.csv', ['Name', 'DisplayName', 'Description'], [[o['key'], o['title'], o['text']] for o in d['ccOpts']])

# ── Narrative ────────────────────────────────────────────────────────────────
ev_rows, ch_rows = [], []
for e in d['events']:
    ev_rows.append([e['id'], e['title'], e['text'], arr([title(a) for a in e['areas']]) if e.get('areas') else '()', len(e['choices'])])
    for i, c in enumerate(e['choices']):
        ch_rows.append([f"{e['id']}_{i}", e['id'], i, c['label'], title(c['kind']), c.get('reply') or ''])
write('DT_Events.csv', ['Name', 'Title', 'Body', 'Settings', 'ChoiceCount'], ev_rows)
write('DT_EventChoices.csv', ['Name', 'Event', 'Order', 'Label', 'ChoiceKind', 'InlineReply'], ch_rows)
for fname, key in (('DT_LilyDialogue.csv', 'dialogue'), ('DT_StoryBeats.csv', 'story')):
    write(fname, ['Name', 'Title', 'Body', 'Choices'],
          [[e['id'], e['title'], e['text'], ' | '.join(e['choices'])] for e in d[key]])
write('DT_IntroLines.csv', ['Name', 'Line'], [[f'intro_{i:02d}', l if isinstance(l, str) else json.dumps(l)] for i, l in enumerate(d['intro'])])

# ── Balance constants ────────────────────────────────────────────────────────
cfg = d['cfg']
bal = [(k, v, 'web CFG') for k, v in cfg.items() if not isinstance(v, dict)]
bal += [
    ('AP_Move', d['apCost']['move'], 'AP per tile moved'), ('AP_UseItem', d['apCost']['item'], 'AP to use an item in combat'),
    ('AP_Reload', d['apCost']['reload'], 'AP to reload'), ('AP_Flee', d['apCost']['flee'], 'AP to attempt flee'), ('AP_Talk', 2, 'AP to talk enemies down'),
    ('CombatTilePx', 40, 'one combat tile in web pixels'), ('TradeMarkupBase', 3.0, 'traders sell at 3x value'), ('TraderRestockDays', 3, ''),
    ('DirtyAfterDays', 2, 'room dirt level 1'), ('FilthyAfterDays', 4, 'room dirt level 2'), ('BucketDueDays', 2, 'toilet bucket'),
    ('CleanHoursPerRoom', 0.5, ''), ('MissingMinMinutes', 360, 'collapse: missing duration'), ('MissingMaxMinutes', 960, ''),
    ('LastDepartureMinute', 1020, 'no setting out after 17:00'), ('MaxExploreEventsPerDay', 2, ''), ('MinMinutesBetweenEvents', 120, ''),
    ('BleedHPPerHour', 2, 'out of combat'), ('BleedHPPerRoundMin', 1, ''), ('BleedHPPerRoundMax', 3, ''), ('PlotArmorFloorHP', 5, ''),
    ('XPCurveBase', 100, 'xp(lvl) = floor(100 * 1.4^(lvl-1))'), ('XPCurveGrowth', 1.4, ''), ('StartAttrPoints', 2, ''), ('StartSkillPoints', 5, ''),
    ('ParentStartHP', 35, ''), ('ChildStartHP', 20, ''),
]
write('DT_Balance.csv', ['Name', 'Value', 'Notes'], bal)
write('DT_WorldMap.csv', ['Name', 'MapX', 'MapY'], [[k, v[0], v[1]] for k, v in pos.items()])
print('done')
