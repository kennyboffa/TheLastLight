// TLLDataRows.h — DataTable row structs for The Last Light (UE5 remake).
//
// One struct per CSV in ue5_remake/Data. Property names match the CSV column
// headers exactly, so each CSV imports straight into a DataTable of its struct.
// Enum values match the strings the exporter writes (Food, Weapon, Human, ...).
// Generated from the web game's data by Tools/export_datatables.py; if you add
// a column there, add the UPROPERTY here with the same name.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "TLLDataRows.generated.h"

// ── Enums ───────────────────────────────────────────────────────────────────

UENUM(BlueprintType)
enum class EItemType : uint8
{
	Food, Water, Medicine, Material, Weapon, Ammo, Clothing, Backpack, Light, Note, Blueprint, Misc, Quest
};

UENUM(BlueprintType)
enum class EEquipSlot : uint8
{
	None, Hands, Light, Chest, Legs, Back
};

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	None, Melee, Firearm
};

UENUM(BlueprintType)
enum class EEnemyKind : uint8
{
	Human, Machine, Animal
};

UENUM(BlueprintType)
enum class ELocationSetting : uint8
{
	Wild, Rural, Urban, Industrial
};

UENUM(BlueprintType)
enum class EChoiceKind : uint8
{
	Action,   // runs game logic, may end the event
	Reply,    // answers in place; the conversation continues
	Branch    // opens a sub-menu of choices
};

// ── Items & crafting ────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLItemRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EItemType ItemType = EItemType::Misc;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float WeightKg = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Value = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bStackable = true;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;

	// Consumables: deltas applied to the user's needs (negative hunger = less hungry)
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float HungerDelta = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float ThirstDelta = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float DepressionDelta = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float HealthDelta = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bNeedsCooking = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bClearsInfection = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bCuresLilySickness = false;

	// Equipment
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EEquipSlot EquipSlot = EEquipSlot::None;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EWeaponType WeaponType = EWeaponType::None;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DamageMin = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DamageMax = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Accuracy = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 AttackAP = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 RangeTiles = 0;
	/** Swings before a melee weapon breaks (0 = never). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Durability = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName AmmoType;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MagazineSize = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Uses = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CarryBonusKg = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Armor = 0.f;
	/** Armor against gunfire; -1 = same as Armor. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float BallisticArmor = -1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float ChildMoodBonus = 0.f;

	// Notes, blueprints, maps
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText NoteText;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName BlueprintFor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bIsAreaMap = false;

	// Remake additions (not in the CSV): art
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UTexture2D> Icon;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UStaticMesh> WorldMesh;
};

USTRUCT(BlueprintType)
struct FTLLRecipeRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName OutputItem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 OutputQty = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TMap<FName, int32> Cost;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bNeedsWorkshop = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bNeedsTools = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bNeedsBlueprint = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName RequiresUpgrade;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CraftHours = 0.5f;
	/** Non-item results: raincatcher, bike, repairWeapon. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Special;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;
};

USTRUCT(BlueprintType)
struct FTLLCookingRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName InputItem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName OutputItem;
};

// ── Shelter ─────────────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLShelterRoomRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 GridCol = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 GridRow = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TMap<FName, int32> BuildCost;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bNeedsTools = false;
	/** Added to AI suspicion (x0.3) when construction finishes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 BuildNoise = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float BuildHours = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MaxLevel = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Effect;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float StorageBonusKg = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TMap<FName, int32> Level2Cost;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Level2Hours = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Level2Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TMap<FName, int32> Level3Cost;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Level3Hours = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Level3Description;
};

USTRUCT(BlueprintType)
struct FTLLShelterUpgradeRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TMap<FName, int32> BuildCost;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bNeedsTools = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 BuildNoise = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float BuildHours = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName RequiresRoom;
	/** Save-game flag set when built (hasWaterFilter, campfire, hasGarden, ...). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName UnlockFlag;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Effect;
};

USTRUCT(BlueprintType)
struct FTLLCropRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 GrowDays = 4;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName OutputItem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 YieldMin = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 YieldMax = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FString FlowerColor;
};

// ── Enemies ─────────────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLEnemyRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EEnemyKind Kind = EEnemyKind::Human;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MaxHP = 10;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Armor = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Accuracy = 60;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Agility = 3;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DamageMin = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DamageMax = 3;
	/** How far (in combat tiles) this type notices you before stealth modifiers. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DetectTiles = 5;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bRanged = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 RangeTiles = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bBoss = false;
	/** Change to AI suspicion when killed (machines: negative = the AI loses track). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 SuspicionOnKill = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName VisualKey;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> HeldWeapons;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftClassPtr<APawn> PawnClass;   // remake addition
};

USTRUCT(BlueprintType)
struct FTLLEnemyDropRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Enemy;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Item;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Min = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Max = 1;
};

USTRUCT(BlueprintType)
struct FTLLEncounterGroupRow : public FTableRowBase
{
	GENERATED_BODY()
	/** Location difficulty 1-4, or a theme key (forest, church). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Tier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 GroupIndex = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Enemy;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MinCount = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MaxCount = 1;
};

// ── World ───────────────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLLocationRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Ambience;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Difficulty = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) ELocationSetting Setting = ELocationSetting::Urban;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName VisualTheme;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bCanHunt = false;
	/** Re-rolled every visit (otherwise seeded per run and persistent). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bRandomLayout = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MapX = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MapY = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 WalkMinutesFromShelter = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UWorld> Level;   // remake addition
};

USTRUCT(BlueprintType)
struct FTLLZoneRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Location;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	/** Web-game pixels along the 2800 px street; scale to Unreal units (see Technical Design). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float StartX = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Width = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName LootTable;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 EnemyChancePct = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 HuntChancePct = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bRequiresLockpick = false;
};

USTRUCT(BlueprintType)
struct FTLLBuildingRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Location;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Zone;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Label;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float RelX = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Floors = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Theme;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName FloorPlan;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName LootQuality;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 EnemyChancePct = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 BossChancePct = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bIsTent = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bRequired = false;
};

USTRUCT(BlueprintType)
struct FTLLLootEntryRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Table;
	/** Area = ground/zone tables, Building = container tables (theme_quality). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName TableKind;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Item;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Min = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Max = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 AppearChancePct = 100;
};

// ── Traders ─────────────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLTraderRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Location;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Building;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Weapon;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Greeting;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText HostileGreeting;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MaxHP = 40;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Armor = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Accuracy = 70;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Agility = 5;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DamageMin = 3;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DamageMax = 6;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bRanged = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 RangeTiles = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float JobPayMultiplier = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> PremiumStock;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> ClearJobLocations;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> DropsOnDeath;
};

USTRUCT(BlueprintType)
struct FTLLTraderStockRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Trader;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Item;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Min = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Max = 1;
};

USTRUCT(BlueprintType)
struct FTLLTraderFetchJobRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Trader;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Item;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MinQty = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 MaxQty = 1;
};

// ── Character creation & run setup ──────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLTraitRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Upside;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Downside;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;
};

USTRUCT(BlueprintType)
struct FTLLDifficultyRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float StatDecayMult = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float SuspicionMult = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FString UIColor;
};

/** Used by DT_Attributes, DT_Skills and DT_RunOptions. */
USTRUCT(BlueprintType)
struct FTLLDescribedRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Effects;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Description;
};

// ── Narrative ───────────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLEventRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Title;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Body;
	/** Which location settings it can happen in; empty = shelter / anywhere. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<ELocationSetting> Settings;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 ChoiceCount = 0;
};

USTRUCT(BlueprintType)
struct FTLLEventChoiceRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Event;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Order = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Label;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EChoiceKind ChoiceKind = EChoiceKind::Action;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText InlineReply;
	/** Remake addition: the Blueprint/StateTree that runs the outcome. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftClassPtr<UObject> OutcomeClass;
};

/** DT_LilyDialogue and DT_StoryBeats. */
USTRUCT(BlueprintType)
struct FTLLStoryRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Title;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Body;
	/** Choice labels separated by " | ". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FString Choices;
};

USTRUCT(BlueprintType)
struct FTLLLineRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Line;
};

// ── Tuning ──────────────────────────────────────────────────────────────────

USTRUCT(BlueprintType)
struct FTLLBalanceRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float Value = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FString Notes;
};

USTRUCT(BlueprintType)
struct FTLLWorldMapRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MapX = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MapY = 0.f;
};
