#include "defines.h"
#include "defines_battle.h"
#include "../include/battle_anim.h"
#include "../include/battle_string_ids.h"
#include "../include/field_weather.h"
#include "../include/random.h"
#include "../include/string_util.h"
#include "../include/window.h"
#include "../include/constants/items.h"

#include "../include/new/ability_battle_effects.h"
#include "../include/new/stat_buffs.h"
#include "../include/new/ability_battle_scripts.h"
#include "../include/new/ability_tables.h"
#include "../include/new/battle_start_turn_start.h"
#include "../include/new/battle_strings.h"
#include "../include/new/battle_script_util.h"
#include "../include/new/battle_util.h"
#include "../include/new/catching.h"
#include "../include/new/cmd49.h"
#include "../include/new/damage_calc.h"
#include "../include/new/dynamax.h"
#include "../include/new/item_battle_effects.h"
#include "../include/new/form_change.h"
#include "../include/new/move_battle_scripts.h"
#include "../include/new/move_tables.h"
#include "../include/new/species_tables.h"
#include "../include/new/text.h"
#include "../include/new/util.h"
#include "../include/new/terastallization.h"

/*
ability_battle_effects.c
	-functions that introduce or moodify battle effects via abilities or otherwise.
	-includes terrain effects and ability pop-up

tables to edit:
	gAbilityRatings
	gWeatherContinuesStringIds
	gFlashFireStringIds
*/

#define SCRIPT_OFFSET(ptr, offset) ((const u8*)((uintptr_t)(ptr) + (intptr_t)(offset)))

extern u8 gStatusConditionString_MentalState[];
extern u8 gStatusConditionString_TauntProblem[];
extern const u8 BattleScript_PsyGravityActivates[];
extern const u8 BattleScript_TelekinesisEnd[];
extern const u8 BattleScript_RattleBellActivates[];
extern const u8 BattleScript_FriendlyGestureActivates[];
extern const u8 BattleScript_HolySovereignActivates[];
extern const u8 BattleScript_EnergyGeneratorActivates[];

const s8 gAbilityRatings[ABILITIES_COUNT] =
{
	[ABILITY_ADAPTABILITY] = 8,
	[ABILITY_AFTERMATH] = 5,
	[ABILITY_AERILATE] = 8,
	#ifdef ABILITY_AIRLOCK
	[ABILITY_AIRLOCK] = 5,
	#endif
	[ABILITY_ANALYTIC] = 5,
	[ABILITY_ANGERPOINT] = 4,
	[ABILITY_ANTICIPATION] = 2,
	[ABILITY_ARENATRAP] = 9,
	[ABILITY_AROMAVEIL] = 3,
	#ifdef ABILITY_ASONESHADOWRIDER
	[ABILITY_ASONESHADOWRIDER] = 7,
	#endif
	#ifdef ABILITY_ASONEICERIDER
	[ABILITY_ASONEICERIDER] = 7,
	#endif
	[ABILITY_AURABREAK] = 3,
	[ABILITY_BADDREAMS] = 4,
	[ABILITY_BATTERY] = 0,
	[ABILITY_BATTLEARMOR] = 2,
	[ABILITY_BATTLEBOND] = 6,
	[ABILITY_BEASTBOOST] = 7,
	[ABILITY_BERSERK] = 5,
	[ABILITY_BIGPECKS] = 1,
	[ABILITY_BLAZE] = 5,
	[ABILITY_BULLETPROOF] = 7,
	[ABILITY_CHEEKPOUCH] = 4,
	[ABILITY_CHLOROPHYLL] = 6,
	[ABILITY_CLEARBODY] = 4,
	[ABILITY_CLOUDNINE] = 5,
	[ABILITY_COLORCHANGE] = 2,
	[ABILITY_COMATOSE] = 6,
	[ABILITY_COMPETITIVE] = 5,
	[ABILITY_COMPOUNDEYES] = 7,
	[ABILITY_CONTRARY] = 8,
	[ABILITY_CORROSION] = 5,
	[ABILITY_CURSEDBODY] = 4,
	[ABILITY_CUTECHARM] = 2,
	[ABILITY_CURIOUSMEDICINE] = 0, //怪药：清队友增益可能帮倒忙，中立评
	[ABILITY_DAMP] = 2,
	[ABILITY_DANCER] = 5,
	[ABILITY_DARKAURA] = 6,
	[ABILITY_DAZZLING] = 5,
	[ABILITY_DEFEATIST] = -1,
	[ABILITY_DEFIANT] = 5,
	[ABILITY_DELTASTREAM] = 10,
	[ABILITY_DESOLATELAND] = 10,
	[ABILITY_DISGUISE] = 8,
	[ABILITY_DOWNLOAD] = 7,
	#ifdef ABILITY_DRAGONSMAW
	[ABILITY_DRAGONSMAW] = 6,
	#endif
	[ABILITY_DRIZZLE] = 9,
	[ABILITY_DROUGHT] = 9,
	[ABILITY_DRYSKIN] = 6,
	[ABILITY_EARLYBIRD] = 4,
	[ABILITY_EFFECTSPORE] = 4,
	[ABILITY_ELECTRICSURGE] = 8,
	[ABILITY_EMERGENCYEXIT] = 3,
	[ABILITY_FAIRYAURA] = 6,
	[ABILITY_FILTER] = 6,
	[ABILITY_FLAMEBODY] = 4,
	[ABILITY_FLAREBOOST] = 5,
	[ABILITY_FLASHFIRE] = 6,
	[ABILITY_FLOWERGIFT] = 4,
	[ABILITY_FLOWERVEIL] = 0,
	[ABILITY_FLUFFY] = 5,
	[ABILITY_FORECAST] = 6,
	[ABILITY_FOREWARN] = 2,
	[ABILITY_FRIENDGUARD] = 0,
	[ABILITY_FRISK] = 3,
	#ifdef ABILITY_FULLMETALBODY
	[ABILITY_FULLMETALBODY] = 4,
	#endif
	[ABILITY_FURCOAT] = 7,
	[ABILITY_GALEWINGS] = 6,
	[ABILITY_GLUTTONY] = 3,
	[ABILITY_GOOEY] = 5,
	[ABILITY_GRASSPELT] = 2,
	[ABILITY_GRASSYSURGE] = 8,
	[ABILITY_GUTS] = 6,
	[ABILITY_HARVEST] = 5,
	[ABILITY_HEALER] = 0,
	[ABILITY_HEATPROOF] = 5,
	[ABILITY_HEAVYMETAL] = -1,
	[ABILITY_HONEYGATHER] = 0,
	[ABILITY_HUGEPOWER] = 10,
	[ABILITY_HUSTLE] = 7,
	[ABILITY_HYDRATION] = 4,
	[ABILITY_HYPERCUTTER] = 3,
	[ABILITY_ICEBODY] = 3,
	[ABILITY_ILLUMINATE] = 0,
	[ABILITY_ILLUSION] = 8,
	[ABILITY_IMMUNITY] = 4,
	[ABILITY_IMPOSTER] = 9,
	[ABILITY_INFILTRATOR] = 6,
	[ABILITY_INNARDSOUT] = 5,
	[ABILITY_INNERFOCUS] = 2,
	[ABILITY_INSOMNIA] = 4,
	[ABILITY_INTIMIDATE] = 7,
	#ifdef ABILITY_IRONBARBS
	[ABILITY_IRONBARBS] = 6,
	#endif
	[ABILITY_IRONFIST] = 6,
	[ABILITY_JUSTIFIED] = 4,
	[ABILITY_KEENEYE] = 1,
	[ABILITY_KLUTZ] = -1,
	[ABILITY_LEAFGUARD] = 2,
	[ABILITY_LEVITATE] = 7,
	[ABILITY_LIGHTMETAL] = 2,
	[ABILITY_LIGHTNINGROD] = 7,
	[ABILITY_LIMBER] = 3,
	[ABILITY_LINGERINGAROMA] = 5,
	[ABILITY_LIQUIDOOZE] = 3,
	[ABILITY_LIQUIDVOICE] = 5,
	[ABILITY_LONGREACH] = 3,
	[ABILITY_MAGICBOUNCE] = 9,
	[ABILITY_MAGICGUARD] = 9,
	[ABILITY_MAGICIAN] = 3,
	[ABILITY_MAGMAARMOR] = 1,
	[ABILITY_MAGNETPULL] = 9,
	[ABILITY_MARVELSCALE] = 5,
	[ABILITY_MEGALAUNCHER] = 7,
	[ABILITY_MERCILESS] = 4,
	[ABILITY_MINUS] = 0,
	[ABILITY_MISTYSURGE] = 8,
	[ABILITY_MOLDBREAKER] = 7,
	[ABILITY_MOODY] = 10,
	[ABILITY_MOTORDRIVE] = 6,
	[ABILITY_MOXIE] = 7,
	#ifdef ABILITY_GRIMNEIGH
	[ABILITY_GRIMNEIGH] = 7,
	#endif
	#ifdef ABILITY_CHILLINGNEIGH
	[ABILITY_CHILLINGNEIGH] = 7,
	#endif
	[ABILITY_MULTISCALE] = 8,
	[ABILITY_MULTITYPE] = 8,
	[ABILITY_MUMMY] = 5,
	[ABILITY_NATURALCURE] = 7,
	[ABILITY_NEUROFORCE] = 6,
	[ABILITY_NOGUARD] = 8,
	[ABILITY_NORMALIZE] = -1,
	[ABILITY_OBLIVIOUS] = 2,
	[ABILITY_OVERCOAT] = 5,
	[ABILITY_OVERGROW] = 5,
	[ABILITY_OWNTEMPO] = 3,
	[ABILITY_PARENTALBOND] = 10,
	[ABILITY_PICKUP] = 1,
	[ABILITY_PICKPOCKET] = 3,
	[ABILITY_PLUS] = 0,
	[ABILITY_POISONHEAL] = 8,
	[ABILITY_POISONPOINT] = 4,
	[ABILITY_POISONTOUCH] = 4,
	[ABILITY_EELEVATE] = 8,
	[ABILITY_POWERCONSTRUCT] = 10,
	#ifdef ABILITY_POWEROFALCHEMY
	[ABILITY_POWEROFALCHEMY] = 0,
	#endif
	[ABILITY_PRANKSTER] = 8,
	[ABILITY_PRESSURE] = 5,
	[ABILITY_PRIMORDIALSEA] = 10,
	[ABILITY_PRISMARMOR] = 6,
	[ABILITY_PROTEAN] = 8,
	[ABILITY_PSYCHICSURGE] = 8,
	#ifdef ABILITY_PUREPOWER
	[ABILITY_PUREPOWER] = 10,
	#endif
	#ifdef ABILITY_QUEENLYMAJESTY
	[ABILITY_QUEENLYMAJESTY] = 6,
	#endif
	[ABILITY_QUICKFEET] = 5,
	[ABILITY_RAINDISH] = 3,
	[ABILITY_RATTLED] = 3,
	[ABILITY_RECEIVER] = 0,
	[ABILITY_RECKLESS] = 6,
	[ABILITY_REGENERATOR] = 8,
	[ABILITY_RIVALRY] = 1,
	[ABILITY_RKSSYSTEM] = 8,
	[ABILITY_ROCKHEAD] = 5,
	[ABILITY_ROUGHSKIN] = 6,
	[ABILITY_RUNAWAY] = 0,
	[ABILITY_SANDFORCE] = 4,
	[ABILITY_SANDRUSH] = 6,
	[ABILITY_SANDSTREAM] = 9,
	[ABILITY_SANDVEIL] = 3,
	[ABILITY_SAPSIPPER] = 7,
	[ABILITY_SCHOOLING] = 6,
	[ABILITY_SCRAPPY] = 6,
	[ABILITY_SERENEGRACE] = 8,
	[ABILITY_SHADOWSHIELD] = 8,
	[ABILITY_SHADOWTAG] = 10,
	[ABILITY_SHEDSKIN] = 7,
	[ABILITY_SHEERFORCE] = 8,
	[ABILITY_SHELLARMOR] = 2,
	[ABILITY_SHIELDDUST] = 5,
	[ABILITY_SHIELDSDOWN] = 6,
	[ABILITY_SIMPLE] = 8,
	[ABILITY_SKILLLINK] = 7,
	[ABILITY_SLOWSTART] = -2,
	[ABILITY_SLUSHRUSH] = 5,
	[ABILITY_SNIPER] = 3,
	[ABILITY_SNOWCLOAK] = 3,
	[ABILITY_SNOWWARNING] = 8,
	[ABILITY_SOLARPOWER] = 3,
	#ifdef ABILITY_SOLIDROCK
	[ABILITY_SOLIDROCK] = 6,
	#endif
	[ABILITY_SOULHEART] = 7,
	[ABILITY_SOUNDPROOF] = 4,
	[ABILITY_SPEEDBOOST] = 9,
	[ABILITY_STAKEOUT] = 6,
	[ABILITY_STALL] = -1,
	[ABILITY_STAMINA] = 6,
	[ABILITY_STANCECHANGE] = 10,
	[ABILITY_STATIC] = 4,
	[ABILITY_STEADFAST] = 2,
	[ABILITY_STEELWORKER] = 6,
	[ABILITY_STENCH] = 1,
	[ABILITY_STICKYHOLD] = 3,
	[ABILITY_STORMDRAIN] = 7,
	[ABILITY_STRONGJAW] = 6,
	[ABILITY_STURDY] = 6,
	[ABILITY_SUCTIONCUPS] = 2,
	[ABILITY_SUPERLUCK] = 3,
	[ABILITY_SURGESURFER] = 4,
	[ABILITY_SWARM] = 5,
	[ABILITY_SWEETVEIL] = 4,
	[ABILITY_SWIFTSWIM] = 6,
	[ABILITY_SYMBIOSIS] = 0,
	[ABILITY_SYNCHRONIZE] = 4,
	[ABILITY_TANGLEDFEET] = 2,
	#ifdef ABILITY_TANGLINGHAIR
	[ABILITY_TANGLINGHAIR] = 5,
	#endif
	[ABILITY_TECHNICIAN] = 8,
	[ABILITY_TELEPATHY] = 0,
	#ifdef ABILITY_TERAVOLT
	[ABILITY_TERAVOLT] = 7,
	#endif
	[ABILITY_THICKFAT] = 7,
	[ABILITY_TINTEDLENS] = 7,
	[ABILITY_TORRENT] = 5,
	[ABILITY_TOXICBOOST] = 6,
	[ABILITY_TOUGHCLAWS] = 7,
	[ABILITY_TRACE] = 6,
	#ifdef ABILITY_TRANSISTOR
	[ABILITY_TRANSISTOR] = 6,
	#endif
	[ABILITY_TRIAGE] = 7,
	[ABILITY_TRUANT] = -2,
	#ifdef ABILITY_TURBOBLAZE
	[ABILITY_TURBOBLAZE] = 7,
	#endif
	[ABILITY_UNAWARE] = 6,
	[ABILITY_UNBURDEN] = 7,
	[ABILITY_UNNERVE] = 3,
	[ABILITY_VICTORYSTAR] = 6,
	#ifdef ABILITY_VITALSPIRIT
	[ABILITY_VITALSPIRIT] = 4,
	#endif
	[ABILITY_VOLTABSORB] = 7,
	[ABILITY_WATERABSORB] = 7,
	[ABILITY_WATERBUBBLE] = 8,
	[ABILITY_WATERCOMPACTION] = 4,
	[ABILITY_WATERVEIL] = 4,
	[ABILITY_WEAKARMOR] = 2,
	#ifdef ABILITY_WHITESMOKE
	[ABILITY_WHITESMOKE] = 4,
	#endif
	#ifdef ABILITY_WIMPOUT
	[ABILITY_WIMPOUT] = 3,
	#endif
	[ABILITY_WONDERGUARD] = 10,
	[ABILITY_WONDERSKIN] = 4,
	[ABILITY_ZENMODE] = -1,
	[ABILITY_INTREPIDSWORD] = 3,
	[ABILITY_UNICORNPEGASUS] = 3,
	[ABILITY_BALLFETCH] = 0,
	[ABILITY_COTTONDOWN] = 3,
	[ABILITY_MIRRORARMOR] = 6,
	[ABILITY_GULPMISSILE] = 3,
	[ABILITY_STALWART] = 2,
	#ifdef ABILITY_PROPELLERTAIL
	[ABILITY_PROPELLERTAIL] = 3,
	#endif
	[ABILITY_STEAMENGINE] = 3,
	[ABILITY_PUNKROCK] = 2,
	[ABILITY_SANDSPIT] = 5,
	[ABILITY_ICESCALES] = 7,
	[ABILITY_RIPEN] = 4,
	[ABILITY_ICEFACE] = 4,
	[ABILITY_POWERSPOT] = 2, //UPDATE
	[ABILITY_MIMICRY] = 2,
	[ABILITY_SCREENCLEANER] = 3,
	[ABILITY_NEUTRALIZINGGAS] = 5,
	[ABILITY_HUNGERSWITCH] = 2,
	[ABILITY_PASTELVEIL] = 4,
	[ABILITY_STEELYSPIRIT] = 2,
	[ABILITY_PERISHBODY] = -1,
	[ABILITY_WANDERINGSPIRIT] = 2,
	[ABILITY_GORILLATACTICS] = 4,
	[ABILITY_ORACLE] = 4,
	[ABILITY_RATTLEBELL] = 4,
	[ABILITY_FRIENDLYGESTURE] = 4,
	[ABILITY_QUARKDRIVE] = 2,
	[ABILITY_SEEDSOWER] = 5,
	[ABILITY_THERMALEXCHANGE] = 6,
	[ABILITY_ANGERSHELL] = 6,
	[ABILITY_PURIFYINGSALT] = 7,
	[ABILITY_WELLBAKEDBODY] = 6,
	[ABILITY_WINDRIDER] = 6,
	[ABILITY_NIGHTVISIONEYE] = 6,
	[ABILITY_OVERCLOCK] = 6,
	[ABILITY_PSYCHOCALC] = 6,
	[ABILITY_GUARDDOG] = 5,
	[ABILITY_ROCKYPAYLOAD] = 5,
	[ABILITY_WINDPOWER] = 5,
	[ABILITY_ZEROTOHERO] = 7,
	[ABILITY_COMMANDER] = 3,
	[ABILITY_ELECTROMORPHOSIS] = 6,
	[ABILITY_PROTOSYNTHESIS] = 7,
	[ABILITY_GOODASGOLD] = 8,
	[ABILITY_VESSELOFRUIN] = 7,
	[ABILITY_SWORDOFRUIN] = 7,
	[ABILITY_TABLETSOFRUIN] = 7,
	[ABILITY_BEADSOFRUIN] = 7,
	[ABILITY_ORICHALCUMPULSE] = 8,
	[ABILITY_HADRONENGINE] = 8,
	[ABILITY_OPPORTUNIST] = 6,
	[ABILITY_CUDCHEW] = 5,
	[ABILITY_SHARPNESS] = 7,
	[ABILITY_SUPREMEOVERLORD] = 8,
	[ABILITY_COSTAR] = 5,
	[ABILITY_TOXICDEBRIS] = 5,
	[ABILITY_ARMORTAIL] = 6,
	[ABILITY_EARTHEATER] = 7,
	[ABILITY_MYCELIUMMIGHT] = 5,
	[ABILITY_HOSPITALITY] = 5,
	[ABILITY_MINDSEYE] = 6,
	[ABILITY_EMBODYASPECTTEALMASK] = 6,
	[ABILITY_EMBODYASPECTHEARTHFLAMEMASK] = 6,
	[ABILITY_EMBODYASPECTWELLSPRINGMASK] = 6,
	[ABILITY_EMBODYASPECTCORNERSTONEMASK] = 6,
	[ABILITY_TOXICCHAIN] = 6,
	[ABILITY_SUPERSWEETSYRUP] = 5,
	[ABILITY_TERASHIFT] = 7,
	[ABILITY_TERASHELL] = 8,
	[ABILITY_TERAFORMZERO] = 6,
	[ABILITY_POISONPUPPETEER] = 5,
	[ABILITY_PIERCINGDRILL] = 6,
	[ABILITY_DRAGONIZE] = 6,
	[ABILITY_CRIMSONEYE] = 5,
	[ABILITY_MEGASOL] = 6,
	[ABILITY_FIREMANE] = 5,
	[ABILITY_SILENTGRUDGE] = 5,
	[ABILITY_SPICYSPRAY] = 5,
	[ABILITY_FUJIN] = 5,
	[ABILITY_SONILATE] = 7,
	[ABILITY_IMPROVISE] = 5,
	[ABILITY_WAVEFIST] = 7,
	[ABILITY_STEELDEFENSE] = 7,
	[ABILITY_CUTANDRUN] = 3,
	[ABILITY_PSYGRAVITY] = 5,
	[ABILITY_ENERGYGENERATOR] = 6,
	[ABILITY_PHOENIXGUARD] = 6,
	[ABILITY_HEAVYARMOR] = 6,
	[ABILITY_MEMENTOPATTERN] = 6,
	[ABILITY_SPIDERSENSE] = 6,
	[ABILITY_AQUAREGEN] = 5,
	[ABILITY_QUICKCHARGE] = 6,
	[ABILITY_ICEDEITY] = 6,
	[ABILITY_THUNDERDEITY] = 6,
	[ABILITY_FIREDEITY] = 6,
	[ABILITY_GRASSDASH] = 6,
	[ABILITY_MUTANTADAPT] = 7,
	[ABILITY_PSYCHOREBOUND] = 6,
	[ABILITY_SHADOWHEAL] = 6,
	[ABILITY_NINECOLOR] = 10,
	[ABILITY_FLOWERBLADE] = 6,
	[ABILITY_FOGGYVEIL] = 5,
	[ABILITY_BIOSHELL] = 6,
	[ABILITY_HEAVYHAMMER] = 6,
	[ABILITY_BROKENCLAW] = 6,
	[ABILITY_STELLARENERGY] = 6,
	[ABILITY_SPEEDDIVE] = 6,
	[ABILITY_SPIKECLAW] = 6,
	[ABILITY_AURAGUARD] = 6,
	[ABILITY_BRUTALFORCE] = 6,
	[ABILITY_PHANTOMWALL] = 6,
	[ABILITY_VAMPIRE] = 6,
	[ABILITY_TRICKROOMENTRY] = 7,
	[ABILITY_SUNNYDISPOSITION] = 5,
	[ABILITY_SELFMOTIVATION] = 6,
	[ABILITY_TEAPARTY] = 6,
	[ABILITY_FALLINGCOCONUT] = 5,
	[ABILITY_EVILSPIRIT] = 6,
	[ABILITY_DESERTSONG] = 5,
	[ABILITY_SOOTHELINGSCALE] = 6,
	[ABILITY_BOUNTIFULFRUIT] = 6,
	[ABILITY_ICECRYSTALPURGE] = 6,
	[ABILITY_REVIVAL] = 9,
	[ABILITY_NIRVANA] = 10,
	[ABILITY_SNOOZE] = 3,
	[ABILITY_SOULEATER] = 6,
	[ABILITY_VALIANT] = 7,
	[ABILITY_CRESCENTSLUMBER] = 7,
	[ABILITY_DOUBLEBARREL] = 8,
	[ABILITY_LEYLINEGUARD] = 7,
	[ABILITY_HIGHVOLTAGE] = 5,
	[ABILITY_FRIGIDBODY] = 5,
	[ABILITY_SPECIALORDER] = 3, //特级: 同不挠之剑(出场上升)
	[ABILITY_HOLYSOVEREIGN] = 5, //圣灵主宰: 出场将对手全体变为一般属性
	[ABILITY_UNRULYHEART] = 7, //桀骜之心: 受到水属性招式伤害减半, 火属性招式威力1.5倍
	[ABILITY_VIGOROUSKING] = 7,
};

const u16 gWeatherContinuesStringIds[] =
{
	STRINGID_ITISRAINING,		//No Weather
	STRINGID_ITISRAINING, 		//Sunnny Weather with Clouds in Water
	STRINGID_ITISRAINING,		//Regular Weather
	STRINGID_ITISRAINING,   	//Rainy Weather
	STRINGID_STARTEDHAIL, 		//Light Snow
	STRINGID_ITISRAINING,		//Thunderstorm
	STRINGID_CUSTOMSTRING, 		//Steady Mist
	STRINGID_CUSTOMSTRING, 		//Steady Snowing
	STRINGID_SANDSTORMISRAGING,	//Sandstorm
	STRINGID_CUSTOMSTRING, 		//Mist from Top Right Corner
	STRINGID_CUSTOMSTRING, 		//Dense Bright Mist
	STRINGID_ITISRAINING,		//Cloudy
	STRINGID_SUNLIGHTSTRONG, 	//Drought
	STRINGID_ITISRAINING,		//Downpour
	STRINGID_CUSTOMSTRING, 		//Underwater Mist
	STRINGID_ITISRAINING,		//???
	STRINGID_CUSTOMSTRING, 		//Vicious Sandstorm
};

const u16 gFlashFireStringIds[] =
{
	STRINGID_PKMNRAISEDFIREPOWERWITH, STRINGID_ITDOESNTAFFECT
};

extern u8 CastformDataTypeChange(u8 bank);
extern void TransformPokemon(u8 bankAtk, u8 bankDef);

//This file's functions:
static u8 CalcMovePowerForForewarn(u16 move);
static u8 ActivateWeatherAbility(u16 flags, u16 item, u8 bank, u8 animArg, u8 stringIndex, bool8 moveTurn);
static u8 TryActivateTerrainAbility(u8 terrain, u8 anim, u8 bank);
static bool8 ImmunityAbilityCheck(u8 bank, u32 status, const u8* string);
static bool8 CanBeAffectedByIntimidate(u8 bank);
static bool8 CanBeAffectedByPsyGravity(u8 bank);

static bool8 AllMainStatsButOneAreMinned(u8 bank);
// For Terastallization
extern bool8 IsTerastallized(u8 bank);


// 冰晶净化：清除bank一侧的全部钉子（撒菱/毒菱/隐形岩/黏黏网/钢刺），有清除时返回TRUE
// 供 SwitchIn_Abilities 出场特性入口，以及 switching.c 中钉子伤害结算前（先清场再吃钉子）调用
bool8 TryClearEntryHazards(u8 bank)
{
	u8 side = SIDE(bank);
	bool8 cleared = FALSE;

	// 撒菱
	if (gSideTimers[side].spikesAmount > 0)
	{
		gSideTimers[side].spikesAmount = 0;
		cleared = TRUE;
	}

	// 毒菱
	if (gSideTimers[side].tspikesAmount > 0)
	{
		gSideTimers[side].tspikesAmount = 0;
		cleared = TRUE;
	}

	// 隐形岩
	if (gSideTimers[side].srAmount > 0)
	{
		gSideTimers[side].srAmount = 0;
		cleared = TRUE;
	}

	// 黏黏网
	if (gSideTimers[side].stickyWeb)
	{
		gSideTimers[side].stickyWeb = 0;
		gSideTimers[side].stickyWebBank = 0;
		cleared = TRUE;
	}

	// 钢刺
	if (gSideTimers[side].steelsurge)
	{
		gSideTimers[side].steelsurge = 0;
		gSideTimers[side].psychicSuppression = 0;
		cleared = TRUE;
	}

	if (cleared)
		gSideStatuses[side] &= ~(SIDE_STATUS_SPIKES); //主标志位一并清除（钉子投放/伤害消耗端都读它）

	return cleared;
}

u16 GetHighestStat(u8 bankAtk)
{
	u32 stats[STAT_SPDEF + 1]; //Create new array to avoid modifying original stats
	u16 maxStatId;
	u8 stat, stage;

	stats[STAT_ATK] = gBattleMons[bankAtk].attack;
	stats[STAT_DEF] = gBattleMons[bankAtk].defense;
	stats[STAT_SPATK] = gBattleMons[bankAtk].spAttack;
	stats[STAT_SPDEF] = gBattleMons[bankAtk].spDefense;
	stats[STAT_SPEED] = gBattleMons[bankAtk].speed;

	//官方：最高项判定计入能力变化（黏黏网降速等），但不计道具/特性/状态等其他修正
	for (stat = STAT_ATK; stat <= STAT_SPDEF; ++stat)
	{
		stage = gBattleMons[bankAtk].statStages[stat - 1];
		stats[stat] = stats[stat] * gStatStageRatios[stage][0] / gStatStageRatios[stage][1];
	}

	maxStatId = STAT_ATK;
	for (stat = STAT_DEF; stat <= STAT_SPDEF; ++stat) //同项取先：攻击>防御>特攻>特防>速度
	{
		if (stats[stat] > stats[maxStatId])
			maxStatId = stat;
	}
	return maxStatId;
}

u16 GetHighestStatMon(struct Pokemon* mon, u8 side)
{
	u32 stats[STAT_SPDEF + 1]; //Create new array to avoid modifying original stats
	u16 maxStatId;
	u8 stat;

	stats[STAT_ATK] = mon->attack;
	stats[STAT_DEF] = mon->defense;
	stats[STAT_SPATK] = mon->spAttack;
	stats[STAT_SPDEF] = mon->spDefense;
	stats[STAT_SPEED] = mon->speed;

	//替补兽预测：上场时能力阶段全为0，但黏黏网会先降1级速度再判定最高项
	if (gSideTimers[side].stickyWeb
	&& IsMonAffectedByHazards(mon)
	&& CheckMonGrounding(mon))
		stats[STAT_SPEED] = stats[STAT_SPEED] * 2 / 3;

	maxStatId = STAT_ATK;
	for (stat = STAT_DEF; stat <= STAT_SPDEF; ++stat) //同项取先：攻击>防御>特攻>特防>速度
	{
		if (stats[stat] > stats[maxStatId])
			maxStatId = stat;
	}
	return maxStatId;
}

bool8 IsParadoxBoostActive(u8 bank)
{
	ability_t ability = ABILITY(bank);
	if (gNewBS->boosterEnergyActivated[bank])
		return ability == ABILITY_PROTOSYNTHESIS || ability == ABILITY_QUARKDRIVE;
	if (ability == ABILITY_PROTOSYNTHESIS)
		return (gBattleWeather & WEATHER_SUN_ANY) && WEATHER_HAS_EFFECT; //官方：遮阳伞不影响古代活性发动
	if (ability == ABILITY_QUARKDRIVE)
		return gTerrainType == ELECTRIC_TERRAIN; //官方：无论持有者是否接地均发动
	return FALSE;
}

u8 GetParadoxBoostedStat(u8 bank)
{
	if (gNewBS->paradoxBoostedStat[bank] >= STAT_ATK) //激活时已按当前能力变化锁定最高项
		return gNewBS->paradoxBoostedStat[bank];
	return GetHighestStat(bank); //中途获得特性等未锁定场景兜底
}

void FreeTatsugiriFromMouth(u8 tatsugiri)
{
	//The Tatsugiri can choose actions again
	gAbsentBattlerFlags &= ~gBitTable[tatsugiri];
	gStatuses3[tatsugiri] &= ~STATUS3_UNDERWATER;
}

//Tatsugiri with Commander enters an ally Dondozo's mouth: Dondozo gains two stages to
//Attack, Defense, Sp. Atk, Sp. Def and Speed and can't leave the field (not even by
//forced switches), while Tatsugiri can't act or be targeted anymore.
//The pairing is tracked with the host's party index so it survives a battler's own
//switch-in data wipe (which can happen during a simultaneous double switch).
static bool8 ActivateCommanderInner(u8 tatsugiri, bool8 reactivating)
{
	u8 dondozo;
	u8 side;
	u8 host;

	if (!IS_DOUBLE_BATTLE
	||  (gBattleTypeFlags & BATTLE_TYPE_MULTI) //Commander doesn't activate in Multi Battles
	||  ABILITY(tatsugiri) != ABILITY_COMMANDER
	||  (gNewBS->commanderFaintedSides & gBitTable[SIDE(tatsugiri)]) //A Tatsugiri already fainted in a mouth, so Commander can't activate again
	||  (!reactivating && (gNewBS->inCommanderMouth & gBitTable[tatsugiri])))
		return FALSE;

	dondozo = PARTNER(tatsugiri);
	if (!BATTLER_ALIVE(dondozo) || SPECIES(dondozo) != SPECIES_DONDOZO)
		return FALSE;

	side = SIDE(tatsugiri);
	host = gNewBS->commanderHost[side];

	if (host == gBattlerPartyIndexes[dondozo] && (gNewBS->commanderTrapped & gBitTable[dondozo]))
	{
		//This exact pairing already exists (bank flags may have just been wiped by this
		//Tatsugiri's own switch-in during a double switch) - just re-apply the in-mouth state.
		gNewBS->inCommanderMouth |= gBitTable[tatsugiri];
		gStatuses3[tatsugiri] |= STATUS3_UNDERWATER;
		gAbsentBattlerFlags |= gBitTable[tatsugiri];
		return FALSE;
	}

	gNewBS->inCommanderMouth |= gBitTable[tatsugiri];
	gNewBS->commanderTrapped |= gBitTable[dondozo];
	gNewBS->commanderHost[side] = gBattlerPartyIndexes[dondozo];
	gBattleMons[dondozo].status2 |= STATUS2_ESCAPE_PREVENTION; //Dondozo can't voluntarily switch out even if the Tatsugiri faints
	gStatuses3[tatsugiri] |= STATUS3_UNDERWATER; //The Tatsugiri enters a permanent underwater state
	gAbsentBattlerFlags |= gBitTable[tatsugiri]; //Vanilla skips "absent" battlers during action selection, so no moves can ever be chosen for the Tatsugiri

	gBattleScripting.bank = tatsugiri;
	gBankTarget = dondozo;
	gBattleStringLoader = gText_CommanderActivate;
	BattleScriptPushCursorAndCallback(BattleScript_CommanderActivates);
	return TRUE;
}

bool8 TryActivateCommander(u8 tatsugiri)
{
	return ActivateCommanderInner(tatsugiri, FALSE);
}

//Called when a Dondozo switches in: a Tatsugiri with Commander already on the field
//jumps into its mouth and Commander activates again. During a simultaneous double
//switch the Tatsugiri may still hold a stale mouth mark from the Dondozo that's
//leaving - re-activating here re-links it to the fresh one.
bool8 TryReactivateCommanderForDondozo(u8 dondozo)
{
	return ActivateCommanderInner(PARTNER(dondozo), TRUE);
}

//盾之防守专用: 该招式对 bankDef 一侧是否构成「全体攻击」
//以静态 target 表为准 + 显式补充双炮管 (运行时把单体攻击招式变为全体, 静态表看不到);
//不用 GetBaseMoveTarget: 它还会叠广域战力/天崩地裂等招式特例扩散, 实测冲浪场景行为与静态语义不一致
static bool8 IsSpreadAttackForSteelDefense(u16 move, u8 bankAtk)
{
	u8 target = gBattleMoves[move].target;

	if (ABILITY(bankAtk) == ABILITY_DOUBLEBARREL
	&& target == MOVE_TARGET_SELECTED
	&& SPLIT(move) != SPLIT_STATUS)
		target = MOVE_TARGET_BOTH;

	//广域战力(精神场地)/天崩地裂(沙暴): 运行时扩散为全体攻击, 盾之防守同样拦截
	if (move == MOVE_EXPANDINGFORCE
	&& IS_DOUBLE_BATTLE
	&& gTerrainType == PSYCHIC_TERRAIN
	&& CheckGrounding(bankAtk))
		target = MOVE_TARGET_BOTH;

	if (move == MOVE_TYRANTQUAKE
	&& IS_DOUBLE_BATTLE
	&& gBattleWeather & WEATHER_SANDSTORM_ANY
	&& WEATHER_HAS_EFFECT)
		target = MOVE_TARGET_BOTH;

	return target & (MOVE_TARGET_BOTH | MOVE_TARGET_FOES_AND_ALLY);
}

static bool8 ApplyEnergyGeneratorBoost(u8 bank)
{
	if (STAT_STAGE(bank, STAT_SPATK) >= STAT_STAGE_MAX)
		return FALSE;

	gBankAttacker = bank;
	STAT_STAGE(bank, STAT_SPATK)++;
	QueueOpportunistCopies(bank, STAT_SPATK, 1);
	gBattleScripting.statChanger = STAT_SPATK | INCREASE_1;
	PREPARE_STAT_BUFFER(gBattleTextBuff1, STAT_SPATK);
	PREPARE_STAT_ROSE(gBattleTextBuff2);
	gNewBS->statRoseThisRound[bank] = TRUE;
	return TRUE;
}

void SetNextEnergyGeneratorTarget(void)
{
	u8 holder = gBattleScripting.bank;
	u8 partner = PARTNER(holder);

	if (gBankAttacker == holder
	&& IS_DOUBLE_BATTLE
	&& BATTLER_ALIVE(partner)
	&& IsOfType(partner, TYPE_ELECTRIC)
	&& ApplyEnergyGeneratorBoost(partner))
	{
		gBattleCommunication[0] = 0;
		return;
	}

	gBattleCommunication[0] = 0xFF;
}

u8 AbilityBattleEffects(u8 caseID, u8 bank, ability_t ability, ability_t special, u16 moveArg)
{
	int i;
	u8 effect = 0;
	u16 speciesAtk;
	u16 speciesDef;
	u32 pidAtk;
	u32 pidDef;
	u16 move;
	u8 moveType;
	u8 side;
	u8 target1;

	if (gBattleTypeFlags & (BATTLE_TYPE_SAFARI | BATTLE_TYPE_OLD_MAN))
		return FALSE;

	if (gBankAttacker >= gBattlersCount)
		gBankAttacker = bank;

	speciesAtk = gBattleMons[gBankAttacker].species;
	pidAtk = gBattleMons[gBankAttacker].personality;

	speciesDef = gBattleMons[gBankTarget].species;
	pidDef = gBattleMons[gBankTarget].personality;

	if (special)
		gLastUsedAbility = special;
	else
		gLastUsedAbility = ABILITY(bank);

	if (moveArg)
		move = moveArg;
	else
		move = gCurrentMove;

	moveType = gBattleStruct->dynamicMoveType;

	#ifndef NO_GHOST_BATTLES
		if ((gBattleTypeFlags & (BATTLE_TYPE_SCRIPTED_WILD_1 | BATTLE_TYPE_GHOST)) == BATTLE_TYPE_GHOST)
		{
			if (SIDE(bank) == B_SIDE_OPPONENT)
				return FALSE; //Ghost's abilities don't activate

			switch (gLastUsedAbility) {		//All of these abilities either use or make changes to
				case ABILITY_INTIMIDATE:
				case ABILITY_BRUTALFORCE:
				case ABILITY_SUPERSWEETSYRUP:	//the unidentified Ghost. In FR, only Intimidate and
				case ABILITY_TRACE:			//Trace were included in this list. It has thus been
				case ABILITY_DOWNLOAD:		//been expanded to support newer abilities.
				case ABILITY_UNNERVE:
				case ABILITY_ANTICIPATION:
				case ABILITY_FOREWARN:
				case ABILITY_FRISK:
				case ABILITY_IMPOSTER:
				#ifdef ABILITY_ASONESHADOWRIDER
				case ABILITY_ASONESHADOWRIDER:
				#endif
				#ifdef ABILITY_ASONEICERIDER
				case ABILITY_ASONEICERIDER:
				#endif
					return FALSE;
			}
		}
	#endif

	if (gNewBS->skipCertainSwitchInAbilities)
	{
		gNewBS->skipCertainSwitchInAbilities = FALSE;

		switch (gLastUsedAbility) {
			case ABILITY_INTIMIDATE:
			case ABILITY_BRUTALFORCE:
			case ABILITY_SUPERSWEETSYRUP:
			case ABILITY_DOWNLOAD:
			case ABILITY_FOREWARN:
			case ABILITY_IMPOSTER:
			case ABILITY_ANTICIPATION:
			case ABILITY_FRISK:
				gStatuses3[bank] |= STATUS3_SWITCH_IN_ABILITY_DONE;
				break;
			case ABILITY_TRACE: //Trace is the only ability that activates after a U-Turn + faint switch-in
				return FALSE;
		}
	}

	switch (caseID)
	{
	case ABILITYEFFECT_ON_SWITCHIN: // 0;
		gBattleScripting.bank = bank;

		// Tera Shift is an intrinsic, non-suppressible entry transformation.
		// Handle it before STATUS3_SWITCH_IN_ABILITY_DONE, since that marker may
		// already be set while the initial battlers are being brought in.
		#if (defined SPECIES_TERAPAGOS && defined SPECIES_TERAPAGOS_TERASTAL)
		if (!IS_TRANSFORMED(bank) && SPECIES(bank) == SPECIES_TERAPAGOS)
		{
			gLastUsedAbility = ABILITY_TERASHIFT;
			DoFormChange(bank, SPECIES_TERAPAGOS_TERASTAL, TRUE, TRUE, TRUE);
			BattleScriptPushCursorAndCallback(BattleScript_TransformedEnd3);
			++effect;
			break;
		}
		#endif

		if (gStatuses3[bank] & STATUS3_SWITCH_IN_ABILITY_DONE
		&& gLastUsedAbility != ABILITYEFFECT_SWITCH_IN_WEATHER)
			break;

		switch (gLastUsedAbility)
		{
		case ABILITYEFFECT_SWITCH_IN_WEATHER:
			switch (GetCurrentWeather()) {
				case WEATHER_RAIN_LIGHT:
				case WEATHER_RAIN_MED:
					if (!(gBattleWeather & WEATHER_RAIN_ANY))
					{
						gBattleWeather = (WEATHER_RAIN_TEMPORARY | WEATHER_RAIN_PERMANENT);
						gBattleScripting.animArg1 = B_ANIM_RAIN_CONTINUES;
						effect++;
					}
					break;
				case WEATHER_RAIN_HEAVY:
					if (!(gBattleWeather & WEATHER_RAIN_ANY))
					{
						gBattleWeather = (WEATHER_RAIN_TEMPORARY | WEATHER_RAIN_PERMANENT);
						gBattleScripting.animArg1 = B_ANIM_RAIN_CONTINUES;
						effect++;

						#ifdef FLAG_PRIMORDIAL_SEA_BATTLE
						if (FlagGet(FLAG_PRIMORDIAL_SEA_BATTLE))
							gBattleWeather |= (WEATHER_RAIN_PRIMAL | WEATHER_RAIN_DOWNPOUR);
						#endif
					}
					break;
				case WEATHER_SANDSTORM:
					if (!(gBattleWeather & WEATHER_SANDSTORM_ANY))
					{
						gBattleWeather = (WEATHER_SANDSTORM_PERMANENT | WEATHER_SANDSTORM_TEMPORARY);
						gBattleScripting.animArg1 = B_ANIM_SANDSTORM_CONTINUES;

						#ifdef FLAG_VICIOUS_SANDSTORM_BATTLE
						if (FlagGet(FLAG_VICIOUS_SANDSTORM_BATTLE))
							gBattleWeather |= WEATHER_SANDSTORM_PRIMAL;
						#endif

						effect++;
					}
					break;
				case WEATHER_DROUGHT:
					if (!(gBattleWeather & WEATHER_SUN_ANY))
					{
						gBattleWeather = (WEATHER_SUN_PERMANENT | WEATHER_SUN_TEMPORARY);
						gBattleScripting.animArg1 = B_ANIM_SUN_CONTINUES;
						effect++;
					}
					break;

			#ifdef HAIL_IN_BATTLE
				case WEATHER_STEADY_SNOW:
					if (!(gBattleWeather & WEATHER_HAIL_ANY))
					{
						gBattleWeather = (WEATHER_HAIL_PERMANENT | WEATHER_HAIL_TEMPORARY);
						gBattleScripting.animArg1 = B_ANIM_HAIL_CONTINUES;
						gBattleStringLoader = gText_ItIsHailing;
						effect++;
					}
					break;
			#endif

			#ifdef FOG_IN_BATTLE
				#ifdef FOG_IN_BATTLE_1
				case WEATHER_FOG_1:
				#endif
				#ifdef FOG_IN_BATTLE_2
				case WEATHER_FOG_2:
				#endif
				#ifdef FOG_IN_BATTLE_3
				case WEATHER_FOG_3:
				#endif

				#if defined FOG_IN_BATTLE_1 || defined FOG_IN_BATTLE_2 || defined FOG_IN_BATTLE_3 //So dumb people don't cause compilation errors
					if (!(gBattleWeather & WEATHER_FOG_ANY) && !gNewBS->fogBlownAwayByDefog)
					{
						gBattleStringLoader = gText_FogIsDeep;
						gBattleWeather = (WEATHER_FOG_TEMPORARY | WEATHER_FOG_PERMANENT);
						gBattleScripting.animArg1 = B_ANIM_FOG_CONTINUES;
						effect++;
					}
				#endif
			#endif
			}

			if (IsDeltaStreamBattle())
			{
				gBattleWeather = WEATHER_AIR_CURRENT_PRIMAL;
				gBattleScripting.animArg1 = B_ANIM_STRONG_WINDS_CONTINUE;	
				effect++;
			}

			if (effect)
			{
				if (gBattleTypeFlags & BATTLE_TYPE_BATTLE_CIRCUS && gBattleCircusFlags & BATTLE_CIRCUS_WEATHER)
					gBattleWeather |= WEATHER_CIRCUS; //Can't be removed

				if (gBattleWeather & WEATHER_SANDSTORM_PRIMAL)
				{
					gBattleStringLoader = gText_ViciousSandstormBrewed;
					gBattleCommunication[MULTISTRING_CHOOSER] = NELEMS(gWeatherContinuesStringIds) - 1; //Custom string
				}
				else if (gBattleWeather & WEATHER_RAIN_PRIMAL)
				{			
					gBattleStringLoader = gText_PrimordialSeaActivate;
					gBattleCommunication[MULTISTRING_CHOOSER] = NELEMS(gWeatherContinuesStringIds) - 1; //Custom string
				}
				else if (gBattleWeather & WEATHER_AIR_CURRENT_PRIMAL)
				{			
					gBattleStringLoader = gText_DeltaStream;
					gBattleCommunication[MULTISTRING_CHOOSER] = NELEMS(gWeatherContinuesStringIds) - 1; //Custom string
				}
				else
					gBattleCommunication[MULTISTRING_CHOOSER] = GetCurrentWeather();

				BattleScriptPushCursorAndCallback(BattleScript_OverworldWeatherStarts);
			}
			break;

		case ABILITY_DRIZZLE:
			if (!(gBattleWeather & (WEATHER_RAIN_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
			{
				effect = ActivateWeatherAbility(WEATHER_RAIN_PERMANENT | WEATHER_RAIN_TEMPORARY,
												ITEM_EFFECT_DAMP_ROCK, bank, B_ANIM_RAIN_CONTINUES, 0, FALSE);
			}
			else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_RAIN_ANY))
			{
				BattleScriptPushCursorAndCallback(BattleScript_WeatherAbilityBlockedByPrimalWeather);
				effect++;
			}
			break;

		case ABILITY_REVIVAL:
		{
			// 复苏：出场时，将天气变为下雨，并回复最大HP的1/3
			bool8 setRain = FALSE;
			bool8 canHeal = (!BATTLER_MAX_HP(bank) && !IsHealBlocked(bank));

			if (!(gBattleWeather & (WEATHER_RAIN_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
			{
				gBattleWeather = (WEATHER_RAIN_PERMANENT | WEATHER_RAIN_TEMPORARY) & ~(WEATHER_PERMANENT_ANY);
				#ifdef INFINITE_WEATHER
					gWishFutureKnock.weatherDuration = 0;
				#else
					if (ITEM_EFFECT(bank) == ITEM_EFFECT_DAMP_ROCK)
						gWishFutureKnock.weatherDuration = 8;
					else
						gWishFutureKnock.weatherDuration = 5;
				#endif
				gBattleCommunication[MULTISTRING_CHOOSER] = 0; //rain string in gWeatherAbilityStrings
				gBattleScripting.animArg1 = B_ANIM_RAIN_CONTINUES;
				setRain = TRUE;
			}
			else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_RAIN_ANY))
			{
				//原始天气挡雨时只挡雨，回血仍按描述执行（落到下方 canHeal 分支）
				BattleScriptPushCursorAndCallback(BattleScript_WeatherAbilityBlockedByPrimalWeather);
				effect++;
			}

			if (canHeal)
			{
				gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 3);
				gBattleMoveDamage *= -1; //负值表示回复
				gBankAttacker = bank;
				gBattleScripting.bank = bank;
				BattleScriptPushCursorAndCallback(setRain ? BattleScript_RevivalActivates : BattleScript_RevivalHealActivates);
				effect++;
			}
			else if (setRain)
			{
				gBattleScripting.bank = bank;
				BattleScriptPushCursorAndCallback(BattleScript_NewWeatherAbilityActivates);
				effect++;
			}
		}
			break;

		case ABILITY_FOGGYVEIL:
    		if (!(gBattleWeather & (WEATHER_FOG_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
    		{
        		gBattleStringLoader = gText_FogIsDeep;
        		effect = ActivateWeatherAbility(WEATHER_FOG_PERMANENT | WEATHER_FOG_TEMPORARY,
                                        		0xFFFF, bank, B_ANIM_FOG_CONTINUES, 4, FALSE);
    		}
    		else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_FOG_ANY))
    		{
        		BattleScriptPushCursorAndCallback(BattleScript_WeatherAbilityBlockedByPrimalWeather);
        		effect++;
    		}
    		break;

		case ABILITY_SANDSTREAM:
			if (!(gBattleWeather & (WEATHER_SANDSTORM_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
			{
				effect = ActivateWeatherAbility(WEATHER_SANDSTORM_PERMANENT | WEATHER_SANDSTORM_TEMPORARY,
												ITEM_EFFECT_SMOOTH_ROCK, bank, B_ANIM_SANDSTORM_CONTINUES, 1, FALSE);
			}
			else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_SANDSTORM_ANY))
			{
				BattleScriptPushCursorAndCallback(BattleScript_WeatherAbilityBlockedByPrimalWeather);
				effect++;
			}
			break;

		case ABILITY_DROUGHT:
		case ABILITY_ORICHALCUMPULSE:
			if (!(gBattleWeather & (WEATHER_SUN_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
			{
				if (ABILITY(bank) == ABILITY_ORICHALCUMPULSE)
        		{
            		gBattleStringLoader = OrichalcumPulseSetString;
            		effect = ActivateWeatherAbility(WEATHER_SUN_PERMANENT | WEATHER_SUN_TEMPORARY,
                                            	ITEM_EFFECT_HEAT_ROCK, bank, B_ANIM_SUN_CONTINUES, 4, FALSE);
        		}
        		else
				{
					effect = ActivateWeatherAbility(WEATHER_SUN_PERMANENT | WEATHER_SUN_TEMPORARY,
												ITEM_EFFECT_HEAT_ROCK, bank, B_ANIM_SUN_CONTINUES, 2, FALSE);
				}
			}
			else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_SUN_ANY))
			{
				BattleScriptPushCursorAndCallback(BattleScript_WeatherAbilityBlockedByPrimalWeather);
				effect++;
			}
			break;

		case ABILITY_BEADSOFRUIN:
    		{
        		gBattleStringLoader = gText_BeadsofRuin;
        		BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
        		effect++;
    		}
			break;

    	case ABILITY_TABLETSOFRUIN:
			{
    			gBattleStringLoader = gText_TabletsofRuin;
    			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
    			effect++;
			}
    		break;

		case ABILITY_SWORDOFRUIN:
			{
    			gBattleStringLoader = gText_SwordofRuin;
    			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
    			effect++;
			}
    		break;

		case ABILITY_VESSELOFRUIN:
			{
    			gBattleStringLoader = gText_VesselofRuin;
    			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
    			effect++;
			}
    		break;

		case ABILITY_SNOWWARNING:
			if (!(gBattleWeather & (WEATHER_HAIL_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
			{
				gBattleScripting.animArg1 = B_ANIM_HAIL_CONTINUES;
				effect = ActivateWeatherAbility(WEATHER_HAIL_PERMANENT | WEATHER_HAIL_TEMPORARY,
												ITEM_EFFECT_ICY_ROCK, bank, B_ANIM_HAIL_CONTINUES, 3, FALSE);
			}
			else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_HAIL_ANY))
			{
				BattleScriptPushCursorAndCallback(BattleScript_WeatherAbilityBlockedByPrimalWeather);
				effect++;
			}
			break;

		case ABILITY_PRIMORDIALSEA:
			if (!(gBattleWeather & (WEATHER_RAIN_PRIMAL | WEATHER_CIRCUS)))
			{
				gBattleWeather = (WEATHER_RAIN_PERMANENT | WEATHER_RAIN_TEMPORARY |  WEATHER_RAIN_PRIMAL);
				gWishFutureKnock.weatherDuration = 0;
				gBattleScripting.animArg1 = B_ANIM_RAIN_CONTINUES;
				gBattleStringLoader = gText_PrimordialSeaActivate;
				gBattleCommunication[MULTISTRING_CHOOSER] = 4;
				BattleScriptPushCursorAndCallback(BattleScript_NewWeatherAbilityActivates);
				effect++;
			}

			break;

		case ABILITY_DESOLATELAND:
			if (!(gBattleWeather & (WEATHER_SUN_PRIMAL | WEATHER_CIRCUS)))
			{
				gBattleWeather = (WEATHER_SUN_PERMANENT | WEATHER_SUN_TEMPORARY |  WEATHER_SUN_PRIMAL);
				gWishFutureKnock.weatherDuration = 0;
				gBattleScripting.animArg1 = B_ANIM_SUN_CONTINUES;
				gBattleStringLoader = gText_DesolateLandActivate;
				gBattleCommunication[MULTISTRING_CHOOSER] = 4;
				BattleScriptPushCursorAndCallback(BattleScript_NewWeatherAbilityActivates);
				effect++;
			}

			break;

		case ABILITY_DELTASTREAM:
			if (!(gBattleWeather & (WEATHER_AIR_CURRENT_PRIMAL | WEATHER_CIRCUS)))
			{
				bool8 tailwindCleared = FALSE;
				u8 i;

				gBattleWeather = (WEATHER_AIR_CURRENT_PRIMAL);
				gWishFutureKnock.weatherDuration = 0;
				gBattleScripting.animArg1 = B_ANIM_STRONG_WINDS_CONTINUE;
				gBattleStringLoader = gText_DeltaStream;
				gBattleCommunication[MULTISTRING_CHOOSER] = 4;

				//乱流刮起时吹散双方的顺风（乘风借顺风强化的标记一并复位）
				for (i = 0; i < NUM_BATTLE_SIDES; i++)
				{
					if (gNewBS->TailwindTimers[i])
					{
						gNewBS->TailwindTimers[i] = 0;
						tailwindCleared = TRUE;
					}
				}
				for (i = 0; i < MAX_BATTLERS_COUNT; i++)
					gNewBS->windRiderTailwindBoosted[i] = FALSE;

				BattleScriptPushCursorAndCallback(tailwindCleared
					? BattleScript_DeltaStreamClearsTailwind
					: BattleScript_NewWeatherAbilityActivates);
				effect++;
			}

			break;

		case ABILITY_PSYGRAVITY:
			{
        		if (CanBeAffectedByPsyGravity(FOE(bank)) || (IS_DOUBLE_BATTLE && CanBeAffectedByPsyGravity(PARTNER(FOE(bank)))))
            	{
            		gBattleStruct->intimidateBank = bank;
            		gNewBS->intimidateActive = bank + 1;
            		BattleScriptPushCursorAndCallback(BattleScript_PsyGravityActivates);
            		effect++;
        		}
    		}
			break;

		case ABILITY_FRIENDLYGESTURE:
			{
				if ((BATTLER_ALIVE(FOE(bank)) && !IsTaunted(FOE(bank)))
				|| (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(FOE(bank))) && !IsTaunted(PARTNER(FOE(bank)))))
				{
					gBattleStruct->intimidateBank = bank;
					gNewBS->intimidateActive = bank + 1;
					BattleScriptPushCursorAndCallback(BattleScript_FriendlyGestureActivates);
					effect++;
				}
			}
			break;

		case ABILITY_HOLYSOVEREIGN:
			{
				if (BATTLER_ALIVE(FOE(bank))
				|| (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(FOE(bank)))))
				{
					gBattleStruct->intimidateBank = bank;
					gNewBS->intimidateActive = bank + 1;
					BattleScriptPushCursorAndCallback(BattleScript_HolySovereignActivates);
					effect++;
				}
			}
			break;

		case ABILITY_ENERGYGENERATOR:
		{
			u8 target = bank;

			if (!BATTLER_ALIVE(target)
			|| !IsOfType(target, TYPE_ELECTRIC)
			|| STAT_STAGE(target, STAT_SPATK) >= STAT_STAGE_MAX)
			{
				if (!IS_DOUBLE_BATTLE
				|| !BATTLER_ALIVE(PARTNER(bank))
				|| !IsOfType(PARTNER(bank), TYPE_ELECTRIC)
				|| STAT_STAGE(PARTNER(bank), STAT_SPATK) >= STAT_STAGE_MAX)
					break;

				target = PARTNER(bank);
			}

			gBattleScripting.bank = bank;
			if (!ApplyEnergyGeneratorBoost(target))
				break;

			BattleScriptPushCursorAndCallback(BattleScript_EnergyGeneratorActivates);
			effect++;
			break;
		}

		case ABILITY_CRIMSONEYE: //赤色之瞳：出场时随机诅咒对手场上1只，每场战斗只发动1次
		{
			u8 side = SIDE(bank);
			u8 partyId = gBattlerPartyIndexes[bank];
			u8 targets[MAX_BATTLERS_COUNT];
			u8 count = 0;
			u8 i;

			if (gNewBS->oncePerBattleAbilityFlags[side][partyId])
				break;

			//收集对手场上存活、未陷入诅咒、且能被招式命中的宝可梦(与诅咒招式同规则)
			for (i = 0; i < gBattlersCount; ++i)
			{
				if (SIDE(i) != SIDE(bank)
				&& BATTLER_ALIVE(i)
				&& !(gBattleMons[i].status2 & STATUS2_CURSED)
				&& !(gStatuses3[i] & STATUS3_SEMI_INVULNERABLE)
				&& !HasRaidShields(i))
					targets[count++] = i;
			}

			if (count == 0)
				break; //没有可诅咒的目标：不发动，也不消耗次数

			gNewBS->oncePerBattleAbilityFlags[side][partyId] = TRUE;
			gBankTarget = targets[umodsi(Random(), count)]; //随机选1只，脚本按 BANK_TARGET 取用
			gBattleMons[gBankTarget].status2 |= STATUS2_CURSED;
			BattleScriptPushCursorAndCallback(BattleScript_CrimsonEyeActivates);
			effect++;
			break;
		}

		case ABILITY_TERAFORMZERO:
		{
			u8 side = SIDE(bank);
    		u8 partyId = gBattlerPartyIndexes[bank];
				
			if (!gNewBS->oncePerBattleAbilityFlags[side][partyId])
			{
				if (gBattleWeather & WEATHER_ANY)
				{
					gBattleWeather = 0;
					gWishFutureKnock.weatherDuration = 0;
				}
				if (gTerrainType != NO_TERRAIN)
				{
					gTerrainType = NO_TERRAIN;
					gNewBS->TerrainTimer = 0;
				}
					
				gNewBS->oncePerBattleAbilityFlags[side][partyId] = TRUE;
				gBattleStringLoader = gText_TerrainEnds;
				BattleScriptPushCursorAndCallback(BattleScript_TeraformZeroClear);
				effect++;
			}
			break;
		}

		case ABILITY_MUTANTADAPT:
    	{
        	// 显示特性提示
        	gBattleStringLoader = gText_DefensiveToOffensiveActivate;
        	BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);

        	// 替换招式（只改战斗副本；换入时队伍数据会重载，不会污染队伍真招式）
        	for (u8 i = 0; i < MAX_MON_MOVES; i++)
        	{
            	u16 move = gBattleMons[bank].moves[i];
            	u16 newMove = GetDefensiveToOffensiveMove(move);
            	if (newMove != MOVE_NONE)
            	{
                	gBattleMons[bank].moves[i] = newMove;
            	}
        	}

        	effect++;
    	}
    	break;

		case ABILITY_SUPERSWEETSYRUP:
		{
			u8 side = SIDE(bank);
    		u8 partyId = gBattlerPartyIndexes[bank];

			if (!gNewBS->oncePerBattleAbilityFlags[side][partyId])
			{
				if (CanBeAffectedByIntimidate(FOE(bank)) || (IS_DOUBLE_BATTLE && CanBeAffectedByIntimidate(PARTNER(FOE(bank)))))
        		{
            		gNewBS->oncePerBattleAbilityFlags[side][partyId] = TRUE;
					gBattleStruct->intimidateBank = bank;
            		gNewBS->intimidateActive = bank + 1;
					BattleScriptPushCursorAndCallback(BattleScript_IntimidateActivatesEnd333);
            		effect++;
        		}
			}
			break;
		}

		case ABILITY_PHANTOMWALL:
		{
        	u8 side = SIDE(bank);
			u8 applied = FALSE;
        
        	// 检查是否已存在反射壁
        	if (!(gSideStatuses[side] & SIDE_STATUS_REFLECT))
        	{
            	gSideStatuses[side] |= SIDE_STATUS_REFLECT;
            	gSideTimers[side].reflectTimer = 5;
            	gSideTimers[side].reflectBank = bank;
				applied = TRUE;
        	}
        
        	// 检查是否已存在光墙
        	if (!(gSideStatuses[side] & SIDE_STATUS_LIGHTSCREEN))
        	{
            	gSideStatuses[side] |= SIDE_STATUS_LIGHTSCREEN;
            	gSideTimers[side].lightscreenTimer = 5;
            	gSideTimers[side].lightscreenBank = bank;
				applied = TRUE;
        	}

			if (applied)
    		{
        		gBattleStringLoader = gText_PhantomWallActivate;
        		BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
        		effect++;
    		}
    		break;
    	}

		case ABILITY_BRUTALFORCE:
			if (CanBeAffectedByIntimidate(FOE(bank)) || (IS_DOUBLE_BATTLE && CanBeAffectedByIntimidate(PARTNER(FOE(bank)))))
			{
				BattleScriptPushCursorAndCallback(BattleScript_IntimidateActivatesEnd33);
				gBattleStruct->intimidateBank = bank;
				gNewBS->intimidateActive = bank + 1;
				effect++;
			}
			break;

		case ABILITY_INTIMIDATE:
    		if (CanBeAffectedByIntimidate(FOE(bank)) || (IS_DOUBLE_BATTLE && CanBeAffectedByIntimidate(PARTNER(FOE(bank)))))
			{
				BattleScriptPushCursorAndCallback(BattleScript_IntimidateActivatesEnd3);
				gBattleStruct->intimidateBank = bank;
				gNewBS->intimidateActive = bank + 1;
				effect++;
			}
			break;

		case ABILITY_TRICKROOMENTRY:
			if (gNewBS->TrickRoomTimer == 0)
        	{
            	// 设置戏法空间持续5回合
            	gNewBS->TrickRoomTimer = 5;
            
            	// 显示特性弹出框和戏法空间消息
            	BattleScriptPushCursorAndCallback(BattleScript_TrickRoomEntryActivates);
            	effect++;
        	}
			break;

		case ABILITY_FORECAST:
			effect = CastformDataTypeChange(bank);
			if (effect != 0)
			{
				BattleScriptPushCursorAndCallback(BattleScript_CastformChange);
				gBattleStruct->castformToChangeInto = effect - 1;
			}
			break;

		case ABILITY_TRACE: ;
			u8 target2;
			target1 = FOE(bank);
			target2 = PARTNER(target1);

			if (IS_DOUBLE_BATTLE)
			{
				if (*GetAbilityLocation(target1) != ABILITY_NONE && BATTLER_ALIVE(target1)
				&& *GetAbilityLocation(target2) != ABILITY_NONE && BATTLER_ALIVE(target2))
				{
					if (gSpecialAbilityFlags[*GetAbilityLocation(target1)].gTraceBannedAbilities)
						target1 = target2; //Pick the one that might not have a banned Ability
					else if (Random() & 1)
						target1 = target2; //50% chance of picking flank bank

					effect++;
				}
				else if (*GetAbilityLocation(target1) != ABILITY_NONE && BATTLER_ALIVE(target1) != 0)
				{
					//target1 = target1;
					effect++;
				}
				else if (*GetAbilityLocation(target2) != ABILITY_NONE && BATTLER_ALIVE(target2) != 0)
				{
					target1 = target2;
					effect++;
				}
			}
			else //Single Battle
			{
				if (BATTLER_ALIVE(target1) && *GetAbilityLocation(target1) != ABILITY_NONE)
				{
					target1 = target1;
					effect++;
				}
			}

			if (effect)
			{
				ability_t tracedAbility = *GetAbilityLocation(target1);
				if (tracedAbility < ABILITIES_COUNT
				&& !gSpecialAbilityFlags[tracedAbility].gTraceBannedAbilities)
				{
					gBankAttacker = bank;
					*GetAbilityLocation(bank) = tracedAbility;
					SetTookAbilityFrom(bank, target1);
					gLastUsedAbility = tracedAbility;
					BattleScriptPushCursorAndCallback(BattleScript_TraceActivates);

					PREPARE_MON_NICK_WITH_PREFIX_BUFFER(gBattleTextBuff1, target1, gBattlerPartyIndexes[target1])
				}
				else
				{
					effect = FALSE;
				}
			}
			break;

		case ABILITY_CLOUDNINE:
		case ABILITY_AIRLOCK:
			gBattleStringLoader = gText_AirLockActivate;
			BattleScriptPushCursorAndCallback(BattleScript_AirLock);
			effect++;
			break;

		case ABILITY_PRESSURE:
			gBattleStringLoader = gText_PressureActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_MOLDBREAKER:
			gBattleStringLoader = gText_MoldBreakerActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_TURBOBLAZE:
			gBattleStringLoader = gText_TurboblazeActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_TERAVOLT:
			gBattleStringLoader = gText_TeravoltActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_SLOWSTART:
			gNewBS->SlowStartTimers[bank] = 5;
			gBattleStringLoader = gText_SlowStartActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_UNNERVE:
		#ifdef ABILITY_ASONESHADOWRIDER
		case ABILITY_ASONESHADOWRIDER:
		#endif
		#ifdef ABILITY_ASONEICERIDER
		case ABILITY_ASONEICERIDER:
		#endif
			gBankAttacker = bank;
			gBattleStringLoader = gText_UnnerveActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_DARKAURA:
			gBattleStringLoader = gText_DarkAuraActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_FAIRYAURA:
			gBattleStringLoader = gText_FairyAuraActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_AURABREAK:
			gBattleStringLoader = gText_AuraBreakActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_WINDRIDER: //官方：顺风持续期间上场时攻击+1
			if (gNewBS->TailwindTimers[SIDE(bank)]
			&& STAT_STAGE(bank, STAT_STAGE_ATK) < STAT_STAGE_MAX)
			{
				gBankAttacker = bank;
				STAT_STAGE(bank, STAT_STAGE_ATK)++;
				QueueOpportunistCopies(bank, STAT_STAGE_ATK, 1);
				gBattleScripting.statChanger = STAT_STAGE_ATK | INCREASE_1;
				PREPARE_STAT_BUFFER(gBattleTextBuff1, STAT_STAGE_ATK);
				PREPARE_STAT_ROSE(gBattleTextBuff2);
				gNewBS->statRoseThisRound[bank] = TRUE;
				BattleScriptPushCursorAndCallback(BattleScript_AttackerAbilityStatRaiseEnd3);
				effect++;
			}
			break;

		case ABILITY_FIREDEITY: //三神特性归入气场类，上场播报
			gBattleStringLoader = gText_FireDeityActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_THUNDERDEITY:
			gBattleStringLoader = gText_ThunderDeityActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_ICEDEITY:
			gBattleStringLoader = gText_IceDeityActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_COMATOSE:
			gBattleStringLoader = gText_ComatoseActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_ANTICIPATION:
			for (i = 0; i < MAX_MON_MOVES; ++i)
			{
				if (gBattleMons[FOE(bank)].hp)
				{
					move = gBattleMons[FOE(bank)].moves[i];

					if (gBattleMoves[move].effect == EFFECT_0HKO)
					{
						++effect;
						break;
					}

					moveType = gBattleMoves[move].type;
					if (move == MOVE_HIDDENPOWER)
						moveType = GetExceptionMoveType(FOE(bank), move);

					if (MOVE_RESULT_SUPER_EFFECTIVE &
						TypeCalc(move, FOE(bank), bank, NULL))
					{
						++effect;
						break;
					}
				}

				if (IS_DOUBLE_BATTLE
				&&  gBattleMons[PARTNER(FOE(bank))].hp)
				{
					move = gBattleMons[PARTNER(FOE(bank))].moves[i];

					if (gBattleMoves[move].effect == EFFECT_0HKO)
					{
						++effect;
						break;
					}

					moveType = gBattleMoves[move].type;
					if (move == MOVE_HIDDENPOWER)
						moveType = GetExceptionMoveType(PARTNER(FOE(bank)), move);

					if (MOVE_RESULT_SUPER_EFFECTIVE &
						TypeCalc(move, PARTNER(FOE(bank)), bank, NULL))
					{
						++effect;
						break;
					}
				}
			}

			if (effect)
			{
				gBattleStringLoader = gText_AnticipationActivate;
				BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			}

			break;

		case ABILITY_FOREWARN: ;
			u16 strongestMove = MOVE_NONE;
			u8 maxPower = 0;
			u8 strongestTarget = FOE(bank);
			u16 power;

			for (i = 0; i < MAX_MON_MOVES; ++i)
			{
				if (gBattleMons[FOE(bank)].hp != 0)
				{
					move = gBattleMons[FOE(bank)].moves[i];
					if (move != MOVE_NONE)
					{
						power = CalcMovePowerForForewarn(move);

						if (strongestMove == MOVE_NONE)
						{
							strongestMove = move;
							maxPower = power;
							strongestTarget = FOE(bank);
						}
						else if (power > maxPower
						|| (power == maxPower && Random() & 1))
						{
							maxPower = power;
							strongestMove = move;
							strongestTarget = FOE(bank);
						}
					}
				}

				if (IS_DOUBLE_BATTLE
				&&  gBattleMons[PARTNER(FOE(bank))].hp)
				{
					move = gBattleMons[PARTNER(FOE(bank))].moves[i];
					if (move != MOVE_NONE)
					{
						power = CalcMovePowerForForewarn(move);

						if (strongestMove == MOVE_NONE)
						{
							strongestMove = move;
							maxPower = power;
							strongestTarget = PARTNER(FOE(bank));
						}
						else if (power > maxPower
						|| (power == maxPower && Random() & 1))
						{
							maxPower = power;
							strongestMove = move;
							strongestTarget = PARTNER(FOE(bank));
						}
					}
				}
			}

			gBankAttacker = bank;
			gEffectBank = strongestTarget;
			PREPARE_MOVE_BUFFER(gBattleTextBuff1, strongestMove);
			gBattleStringLoader = gText_ForewarnActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_FRISK: ;
			u8 foe = SIDE(bank) ^ BIT_SIDE;
			u8 partner = PARTNER(foe);
			u8 skipFoe = 0xFF;

			//Deal with a Red Card switch-in.
			if (gForceSwitchHelper == Force_Switch_Red_Card)
			{
				skipFoe = gNewBS->originalTargetBackup;

				if (IS_DOUBLE_BATTLE && partner == skipFoe) //The second Frisk target should be skipped
				{
					//Make the skipped target the first one
					u8 temp = partner;
					partner = foe;
					foe = temp;
				}
			}

			if (foe != skipFoe && BATTLER_ALIVE(foe) && ITEM(foe))
			{
				gLastUsedItem = ITEM(foe);
				gEffectBank = foe; //gBankTarget can crash the game after Neutralizing Gas wears off, so use gEffectBank instead
				gBattleStringLoader = gText_FriskActivate;
				RecordItemEffectBattle(foe, ITEM_EFFECT(foe));
				BattleScriptPushCursorAndCallback(BattleScript_Frisk);
				effect++;
			}
			else if (IS_DOUBLE_BATTLE && BATTLER_ALIVE(partner) && ITEM(partner) != ITEM_NONE)
			{
				gLastUsedItem = ITEM(partner);
				gEffectBank = partner;
				gBattleStringLoader = gText_FriskActivate;
				RecordItemEffectBattle(partner, ITEM_EFFECT(partner));
				BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
				effect++;
			}
			break;
	
		case ABILITY_PURIFYINGSALT:
			//官方：获得洁净之盐时已有的异常状态不会解除（免疫只在施加时经 CanBe* 检查）
			break;

		case ABILITY_IMMUNITY:
			effect = ImmunityAbilityCheck(bank, STATUS1_PSN_ANY, gStatusConditionString_Poison);
			break;

		case ABILITY_PASTELVEIL:
			if (gBattleMons[bank].status1 & STATUS1_PSN_ANY
			|| (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(bank)) && gBattleMons[PARTNER(bank)].status1 & STATUS1_PSN_ANY))
			{
				StringCopy(gBattleTextBuff1, gStatusConditionString_Poison);
				gBattleScripting.bank = bank;
				BattleScriptPushCursorAndCallback(BattleScript_PastelVeil);
				effect++;
			}
			break;

		case ABILITY_LIMBER:
			effect = ImmunityAbilityCheck(bank, STATUS1_PARALYSIS, gStatusConditionString_Paralysis);
			break;

		case ABILITY_INSOMNIA:
		case ABILITY_VITALSPIRIT:
			effect = ImmunityAbilityCheck(bank, STATUS1_SLEEP, gStatusConditionString_Sleep);
			break;

		case ABILITY_WATERVEIL:
		case ABILITY_THERMALEXCHANGE:
		case ABILITY_WATERBUBBLE:
			effect = ImmunityAbilityCheck(bank, STATUS1_BURN, gStatusConditionString_Burn);
			break;

		case ABILITY_MAGMAARMOR:
			effect = ImmunityAbilityCheck(bank, STATUS1_FREEZE, gStatusConditionString_Ice);
			break;

		case ABILITY_QUICKCHARGE:
			if (!(gStatuses3[bank] & STATUS3_CHARGED_UP))
        		{
            		gStatuses3[bank] |= STATUS3_CHARGED_UP;
            		gNewBS->ElectroCounter[bank] = TRUE;
            		BattleScriptPushCursorAndCallback(BattleScript_ElectromorphosisActivatess);
            		effect++;
        		}
    		break;

		case ABILITY_ICECRYSTALPURGE:
    	// 冰晶净化：出场时清除我方场上所有场地伤害类效果
    	{
        	if (TryClearEntryHazards(bank))
        	{
            	BattleScriptPushCursorAndCallback(BattleScript_IceCrystalPurgeActivates);
            	effect++;
        	}
    	}
    		break;

		case ABILITY_TEAPARTY:
		{
			u8 side = SIDE(bank);
			u8 partyId = gBattlerPartyIndexes[bank];

			if (!gNewBS->oncePerBattleAbilityFlags[side][partyId])
			{
				bool8 hasTarget = FALSE;
				for (i = 0; i < gBattlersCount; ++i)
				{
					if (i != bank && BATTLER_ALIVE(i))
					{
						hasTarget = TRUE;
						break;
					}
				}

				if (hasTarget)
				{
					gNewBS->oncePerBattleAbilityFlags[side][partyId] = TRUE;
					gBankAttacker = bank;
					gBattleCommunication[2] = bank;
					gBattleScripting.bank = bank;
					BattleScriptPushCursorAndCallback(BattleScript_TeaPartyActivates);
					effect++;
				}
			}
			break;
		}

		case ABILITY_DOWNLOAD:
			{
				u8 statId;
				u32 opposingBank = BATTLE_OPPOSITE(bank);
				u8 defMod = !IsWonderRoomActive() ? STAT_DEF : STAT_SPDEF; //Bug with the official GF code that considers stat stages instead of raw stats under Wonder Room
				u8 spDefMod = !IsWonderRoomActive() ? STAT_SPDEF : STAT_DEF;

				u32 opposingDef = gBattleMons[opposingBank].defense;
				APPLY_STAT_MOD(opposingDef, &gBattleMons[opposingBank], opposingDef, defMod);
				u32 opposingSpDef = gBattleMons[opposingBank].spDefense;
				APPLY_STAT_MOD(opposingSpDef, &gBattleMons[opposingBank], opposingSpDef, spDefMod);

				if (IS_DOUBLE_BATTLE)
				{
					u32 opposingPartnerDef = 0;
					u32 opposingPartnerSpDef = 0;
					opposingBank = PARTNER(opposingBank);
					if (gBattleMons[opposingBank].hp)
					{
						u32 opposingPartnerDef = gBattleMons[opposingBank].defense;
						APPLY_STAT_MOD(opposingPartnerDef, &gBattleMons[opposingBank], opposingPartnerDef, defMod);
						u32 opposingPartnerSpDef = gBattleMons[opposingBank].spDefense;
						APPLY_STAT_MOD(opposingPartnerSpDef, &gBattleMons[opposingBank], opposingPartnerSpDef, spDefMod);
					}

					opposingDef += opposingPartnerDef;
					opposingSpDef += opposingPartnerSpDef;
				}

				if (opposingDef < opposingSpDef)
					statId = STAT_ATK;
				else
					statId = STAT_SPATK;

				if (STAT_STAGE(bank, statId) < STAT_STAGE_MAX)
				{
					gBankAttacker = bank;
					STAT_STAGE(bank, statId)++;
					gNewBS->statRoseThisRound[bank] = TRUE;
					gBattleScripting.statChanger = statId | INCREASE_1;
					PREPARE_STAT_BUFFER(gBattleTextBuff1, statId);
					PREPARE_STAT_ROSE(gBattleTextBuff2);
					BattleScriptPushCursorAndCallback(BattleScript_AttackerAbilityStatRaiseEnd3);
					effect++;
				}
			}
			break;

		case ABILITY_COMMANDER:
			if (TryActivateCommander(bank))
				effect++;
			break;

		case ABILITY_IMPOSTER:
			if (ImposterWorks(bank, FALSE))
			{
				u8 transformBank = GetImposterBank(bank);
				gBankAttacker = bank;
				gBankTarget = transformBank;

				if (IsAuraBoss(gBankTarget)) //Wild boss
				{
					//So you can't cheese the wild bosses
					gBattleStringLoader = gText_TransformFailsOnWildBosses;
					BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
				}
				else
				{
					TransformPokemon(bank, gBankTarget);
					BattleScriptPushCursorAndCallback(BattleScript_ImposterActivates);
				}

				effect++;
			}
			break;

		case ABILITY_SCHOOLING:
			if (!(gBattleMons[bank].status2 & STATUS2_TRANSFORMED))
			{
				if (SPECIES(bank) == SPECIES_WISHIWASHI && gBattleMons[bank].level >= 20
				&&  gBattleMons[bank].hp > (gBattleMons[bank].maxHP / 4))
				{
					DoFormChange(bank, SPECIES_WISHIWASHI_S, FALSE, TRUE, FALSE);
					BattleScriptPushCursorAndCallback(BattleScript_StartedSchoolingEnd3);
					++effect;
				}
				else if (SPECIES(bank) == SPECIES_WISHIWASHI_S
				&& (gBattleMons[bank].level < 20 ||
					gBattleMons[bank].hp <= (gBattleMons[bank].maxHP / 4)))
				{
					DoFormChange(bank, SPECIES_WISHIWASHI, FALSE, TRUE, FALSE);
					BattleScriptPushCursorAndCallback(BattleScript_StoppedSchoolingEnd3);
					++effect;
				}
			}
			break;

		case ABILITY_SHIELDSDOWN:
			if (!(gBattleMons[bank].status2 & STATUS2_TRANSFORMED))
			{
				if (SPECIES(bank) == SPECIES_MINIOR_SHIELD
				&& gBattleMons[bank].hp <= (gBattleMons[bank].maxHP / 2))
				{
					DoFormChange(bank, umodsi(GetBankPartyData(bank)->personality, 7), FALSE, TRUE, FALSE); //Get Minior Colour
					BattleScriptPushCursorAndCallback(BattleScript_ShieldsDownToCoreEnd3);
					++effect;
				}
				else if ((SPECIES(bank) == SPECIES_MINIOR_RED ||
						  SPECIES(bank) == SPECIES_MINIOR_BLUE ||
						  SPECIES(bank) == SPECIES_MINIOR_ORANGE ||
						  SPECIES(bank) == SPECIES_MINIOR_YELLOW ||
						  SPECIES(bank) == SPECIES_MINIOR_INDIGO ||
						  SPECIES(bank) == SPECIES_MINIOR_GREEN ||
						  SPECIES(bank) == SPECIES_MINIOR_VIOLET)
				&& gBattleMons[bank].hp > (gBattleMons[bank].maxHP / 2))
				{
					DoFormChange(bank, SPECIES_MINIOR_SHIELD, FALSE, TRUE, FALSE);
					BattleScriptPushCursorAndCallback(BattleScript_ShieldsDownToMeteorEnd3);
					++effect;
				}
			}
			break;

		case ABILITY_FLOWERGIFT:
			#if (defined SPECIES_CHERRIM && defined SPECIES_CHERRIM_SUN)
			if (!(gBattleMons[bank].status2 & STATUS2_TRANSFORMED))
			{
				switch(SPECIES(bank)) {
					case SPECIES_CHERRIM:
						if (WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_SUN_ANY) && AffectedBySun(bank) && !MoveInMoveset(MOVE_HIDDENPOWER, bank) && ITEM(bank) != ITEM_AWAKEN_CHARM)
						{
							DoFormChange(bank, SPECIES_CHERRIM_SUN, FALSE, FALSE, FALSE);
							BattleScriptPushCursorAndCallback(BattleScript_TransformedEnd3);
							++effect;
						}
						break;

					case SPECIES_CHERRIM_SUN:
						if (!WEATHER_HAS_EFFECT || !(gBattleWeather & WEATHER_SUN_ANY) || !AffectedBySun(bank))
						{
							DoFormChange(bank, SPECIES_CHERRIM, FALSE, FALSE, FALSE);
							BattleScriptPushCursorAndCallback(BattleScript_TransformedEnd3);
							++effect;
						}
				}
			}
			#endif
			break;

		case ABILITY_ZEROTOHERO:
		{
			u8 side = SIDE(bank);
        	u8 partyId = gBattlerPartyIndexes[bank];

			if (gBattleMons[bank].species == SPECIES_PALAFIN_HERO
				&&!gNewBS->oncePerBattleAbilityFlags[side][partyId])
			{
				gBattleStringLoader = gText_ZerotoHeroActivate;
				BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
				gNewBS->oncePerBattleAbilityFlags[side][partyId] = TRUE;
				effect++;
			}
			break;
		}

		case ABILITY_SUPREMEOVERLORD:
		{
			u8 fallenCount = CountFallenPokemonInParty(bank); //Only mons that fainted during this battle count
			if (fallenCount > 5)
				fallenCount = 5; //Boost caps at 50%

			//Snapshot the boost on entry - mons that faint later don't increase it,
			//and reviving doesn't lower it
			gNewBS->supremeOverlordFallenCount[SIDE(bank)][gBattlerPartyIndexes[bank]] = fallenCount;

			if (fallenCount > 0) //Doesn't activate if no party mon has fainted
			{
				gBattleStringLoader = gText_SupremeOverlordActivate;
				BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
				effect++;
			}
			break;
		}

		case ABILITY_ICEFACE:
			#if (defined SPECIES_EISCUE && defined SPECIES_EISCUE_NOICE)
			if (!IS_TRANSFORMED(bank) && SPECIES(bank) == SPECIES_EISCUE_NOICE
			&& WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_HAIL_ANY))
			{
				DoFormChange(bank, SPECIES_EISCUE, FALSE, FALSE, FALSE);
				BattleScriptPushCursorAndCallback(BattleScript_TransformedEnd3);
				++effect;
			}
			#endif
			break;

		case ABILITY_TERASHIFT:
			#if (defined SPECIES_TERAPAGOS && defined SPECIES_TERAPAGOS_TERASTAL)
			if (!IS_TRANSFORMED(bank) && SPECIES(bank) == SPECIES_TERAPAGOS)
			{
				DoFormChange(bank, SPECIES_TERAPAGOS_TERASTAL, FALSE, FALSE, FALSE);
				BattleScriptPushCursorAndCallback(BattleScript_TransformedEnd3);
				++effect;
			}
			#endif
			break;
	
		case ABILITY_ELECTRICSURGE:
		case ABILITY_HADRONENGINE:
			effect = TryActivateTerrainAbility(ELECTRIC_TERRAIN, B_ANIM_ELECTRIC_SURGE, bank);
			break;

		case ABILITY_GRASSYSURGE:
			effect = TryActivateTerrainAbility(GRASSY_TERRAIN, B_ANIM_GRASSY_SURGE, bank);
			break;

		case ABILITY_MISTYSURGE:
			effect = TryActivateTerrainAbility(MISTY_TERRAIN, B_ANIM_MISTY_SURGE, bank);
			break;

		case ABILITY_PSYCHICSURGE:
			effect = TryActivateTerrainAbility(PSYCHIC_TERRAIN, B_ANIM_PSYCHIC_SURGE, bank);
			break;

		case ABILITY_EMBODYASPECTTEALMASK:
		case ABILITY_EMBODYASPECTHEARTHFLAMEMASK:
		case ABILITY_EMBODYASPECTWELLSPRINGMASK:
		case ABILITY_EMBODYASPECTCORNERSTONEMASK:
		case ABILITY_INTREPIDSWORD:
		case ABILITY_DAUNTLESSSHIELD:
		case ABILITY_SPECIALORDER:
		{
			u8 statToRaise = STAT_STAGE_ATK;

        	if (ABILITY(bank) == ABILITY_EMBODYASPECTTEALMASK)               //  → 速度
            	statToRaise = STAT_STAGE_SPEED;
        	else if (ABILITY(bank) == ABILITY_EMBODYASPECTWELLSPRINGMASK)    //  → 特防
            	statToRaise = STAT_STAGE_SPDEF;
        	else if (ABILITY(bank) == ABILITY_EMBODYASPECTCORNERSTONEMASK
				|| ABILITY(bank) == ABILITY_DAUNTLESSSHIELD)   				 //  → 防御
            	statToRaise = STAT_STAGE_DEF;
        	else if (ABILITY(bank) == ABILITY_SPECIALORDER)                  //  → 特攻
            	statToRaise = STAT_STAGE_SPATK;

			if (STAT_STAGE(bank, statToRaise) < STAT_STAGE_MAX)
        	{
            	gBankAttacker = bank;
            	gBattleScripting.bank = bank;  //特性弹窗 (TransferAbilityPopUpHelper) 按 gBattleScripting.bank 取位置与特性名, 不设会显示成别的宝可梦的特性
            	STAT_STAGE(bank, statToRaise)++;
            	QueueOpportunistCopies(bank, statToRaise, 1);
            	gBattleScripting.statChanger = statToRaise | INCREASE_1;
            	PREPARE_STAT_BUFFER(gBattleTextBuff1, statToRaise);
            	PREPARE_STAT_ROSE(gBattleTextBuff2);
            	gNewBS->statRoseThisRound[bank] = TRUE;
            	BattleScriptPushCursorAndCallback(BattleScript_AttackerAbilityStatRaiseEnd3);
            	effect++;
        	}
    	}
			break;

		case ABILITY_SCREENCLEANER:
			RemoveScreensFromSide(B_SIDE_PLAYER);
			RemoveScreensFromSide(B_SIDE_OPPONENT);
			gBattleStringLoader = gText_ScreenCleanerActivate;
			BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
			effect++;
			break;

		case ABILITY_MIMICRY: ;
			const u8* script = TryActivateMimicryForBank(bank);
			if (script != NULL)
			{
				BattleScriptPushCursorAndCallback(BattleScript_End3); //Pop back down to end
				BattleScriptPushCursor();
				gBattlescriptCurrInstr = script;
				effect++;
			}
			break;
		
		case ABILITY_QUARKDRIVE:
		case ABILITY_PROTOSYNTHESIS:
			if ((gBattleWeather & WEATHER_SUN_ANY) && WEATHER_HAS_EFFECT //官方：遮阳伞不影响古代活性发动
			&& !gNewBS->ProtosynthesisActivated[bank]
			&& ABILITY(bank) == ABILITY_PROTOSYNTHESIS)
			{
				gNewBS->ProtosynthesisActivated[bank] = TRUE;
				gNewBS->paradoxBoostedStat[bank] = GetHighestStat(bank); //激活时按当前能力变化锁定最高项
				gBankAttacker = bank;
				gActiveBattler = bank;
				PREPARE_STAT_BUFFER(gBattleTextBuff1, gNewBS->paradoxBoostedStat[bank]);
				BattleScriptPushCursorAndCallback(BattleScript_ProtosynthesisActivates);
				effect++;
			}
			else if(gTerrainType == ELECTRIC_TERRAIN //官方：无论持有者是否接地均发动
			&& !gNewBS->quarkDriveActivated[bank]
			&& ABILITY(bank) == ABILITY_QUARKDRIVE)
			{
				gNewBS->quarkDriveActivated[bank] = TRUE;
				gNewBS->paradoxBoostedStat[bank] = GetHighestStat(bank); //激活时按当前能力变化锁定最高项
				gBankAttacker = bank;
				gActiveBattler = bank;
				PREPARE_STAT_BUFFER(gBattleTextBuff1, gNewBS->paradoxBoostedStat[bank]);
				BattleScriptPushCursorAndCallback(BattleScript_QuarkDriveActivates);
				effect++;
			}
			else if (ITEM_EFFECT(bank) == ITEM_EFFECT_BOOSTER_ENERGY)
			{
				gNewBS->boosterEnergyActivated[bank] = TRUE;
				gNewBS->paradoxBoostedStat[bank] = GetHighestStat(bank);
				gBankAttacker = gActiveBattler = gBattleScripting.bank = bank;
				PREPARE_STAT_BUFFER(gBattleTextBuff1, gNewBS->paradoxBoostedStat[bank]);
				BattleScriptPushCursorAndCallback(BattleScript_BoosterEnergyActivates);
				effect++;
			}
			break;

		case ABILITY_NEUTRALIZINGGAS:
			for (i = 0; i < gBattlersCount; ++i)
			{
				if (!IsAbilitySuppressed(i) //Gastro Acid has higher priority
				&& ABILITY(i) != ABILITY_NONE
				&& !gSpecialAbilityFlags[ABILITY(i)].gNeutralizingGasBannedAbilities)
				{
					ability_t* abilityLoc = GetAbilityLocation(i);
					gNewBS->neutralizingGasBlockedAbilities[i] = *abilityLoc;
					*abilityLoc = 0;
					gNewBS->SlowStartTimers[i] = 0;
				}
			}

			gBattleStringLoader = gText_NeutralizingGasActivate;
			BattleScriptPushCursorAndCallback(BattleScript_NeutralizingGas);
			effect++;
			break;

		case ABILITY_HOSPITALITY:
			if (IS_DOUBLE_BATTLE)
			{
				u8 partner = PARTNER(bank);
				if (BATTLER_ALIVE(partner))
        		{
            		// 检查队友是否满血或处于回复封锁状态
            		if (!BATTLER_MAX_HP(partner) && !IsHealBlocked(partner))
            		{
                		// 回复最大 HP 的 1/4
                		gBattleMoveDamage = MathMax(1, GetBaseMaxHP(partner) / 4);
                		gBattleMoveDamage *= -1;  // 负值表示回复
                
                		gBankTarget = partner;
                		gBattleStringLoader = gText_HospitalityActivate;
                		BattleScriptPushCursorAndCallback(BattleScript_HospitalityActivates);
                		effect++;
            		}
            		// 如果队友满血或无法回复，什么也不做
            		break;
        		}
			}
			break;

		case ABILITY_BOUNTIFULFRUIT:
    		if (IS_DOUBLE_BATTLE)
    		{
        		u8 partner = PARTNER(bank);
        		if (BATTLER_ALIVE(partner))
        		{
            		if (!BATTLER_MAX_HP(partner) && !IsHealBlocked(partner))
            		{
                		u8 divisor = 4;
                		// 青草场地或大晴天 → 1/3
                		if (gTerrainType == GRASSY_TERRAIN
                		|| (WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_SUN_ANY)))
                    		divisor = 3;

                		gBattleMoveDamage = MathMax(1, GetBaseMaxHP(partner) / divisor);
                		gBattleMoveDamage *= -1;
                		gBankTarget = partner;
                		gBattleStringLoader = gText_BountifulFruitActivate;
                		BattleScriptPushCursorAndCallback(BattleScript_HospitalityActivates);
                		effect++;
            		}
        		}
    		}
    		break;

		case ABILITY_SOOTHELINGSCALE:
    		if (IS_DOUBLE_BATTLE)
    		{
        		u8 partner = PARTNER(bank);
        		if (BATTLER_ALIVE(partner))
        		{
            		// 回复 HP
            		if (!BATTLER_MAX_HP(partner) && !IsHealBlocked(partner))
            		{
                		gBattleMoveDamage = MathMax(1, GetBaseMaxHP(partner) / 4);
                		gBattleMoveDamage *= -1;
                		gBankTarget = partner;
                		BattleScriptPushCursorAndCallback(BattleScript_SootheLingScaleActivates);
                		effect++;
            		}
            		// 解除异常
            		else if (gBattleMons[partner].status1 & STATUS1_ANY)
            		{
						gEffectBank = partner;
						ClearBankStatus(gEffectBank);
						BattleScriptPushCursorAndCallback(BattleScript_Healer);
                		effect++;
            		}
        		}
    		}
    		break;
		
		case ABILITY_CURIOUSMEDICINE:
    		if (IS_DOUBLE_BATTLE)
    		{
        		u8 partner = PARTNER(bank);
        		if (BATTLER_ALIVE(partner))
        		{
            		for (i = 0; i < BATTLE_STATS_NO - 1; ++i)
                		gBattleMons[partner].statStages[i] = 6;

            		gBankTarget = partner;
            		gBattleStringLoader = gText_CuriousMedicineActivate;
            		BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
            		effect++;
        		}
    		}
    		break;

		case ABILITY_COSTAR:
    		if (IS_DOUBLE_BATTLE)
    		{
        		u8 partner = PARTNER(bank);
        		if (BATTLER_ALIVE(partner))
        		{
            		for (i = 0; i < BATTLE_STATS_NO - 1; i++)
                		gBattleMons[bank].statStages[i] = gBattleMons[partner].statStages[i];
            
            		gBankTarget = partner;
            		gBattleStringLoader = gText_CostarActivate;
            		BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
            		effect++;
        		}
    		}
    		break;

		}

		switch (gLastUsedAbility) { //These abilities should always activate if they can
			case ABILITY_NONE: //So Unnerve activates the first time when Neutralizing Gas leaves the field
			case ABILITY_FORECAST:
			case ABILITY_FLOWERGIFT:
			case ABILITY_TRACE:
			case ABILITYEFFECT_SWITCH_IN_WEATHER:
				break;
			default:
				gStatuses3[bank] |= STATUS3_SWITCH_IN_ABILITY_DONE;
		}

		break;

	case ABILITYEFFECT_ENDTURN: // 1
			if (BATTLER_ALIVE(bank))
			{
				gBankAttacker = gActiveBattler = gBattleScripting.bank = bank;
				// 新增：意念移物计时器处理
        		if (gNewBS->TelekinesisTimers[bank] > 0)
        		{
            		gNewBS->TelekinesisTimers[bank]--;
            		if (gNewBS->TelekinesisTimers[bank] == 0 && (gStatuses3[bank] & STATUS3_TELEKINESIS))
            		{
                		gStatuses3[bank] &= ~STATUS3_TELEKINESIS;
                		BattleScriptPushCursorAndCallback(BattleScript_TelekinesisEnd);
                		effect++;
                		break;  // 先处理意念移物结束，不继续执行其他能力
            		}
        		}
			switch (gLastUsedAbility)
			{
				case ABILITY_PROTOSYNTHESIS:
				case ABILITY_QUARKDRIVE:
					if (!gNewBS->boosterEnergyActivated[bank]
					&& !IsParadoxBoostActive(bank)
					&& ITEM_EFFECT(bank) == ITEM_EFFECT_BOOSTER_ENERGY)
					{
						gNewBS->boosterEnergyActivated[bank] = TRUE;
						gNewBS->paradoxBoostedStat[bank] = GetHighestStat(bank);
						PREPARE_STAT_BUFFER(gBattleTextBuff1, gNewBS->paradoxBoostedStat[bank]);
						BattleScriptPushCursorAndCallback(BattleScript_BoosterEnergyActivates);
						effect++;
					}
					break;

				case ABILITY_RATTLEBELL:
				{
					u8 healBanks[2] = {bank, bank};
					u8 healCount = 1;
					u8 i;
					if (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(bank)))
					{
						healBanks[1] = PARTNER(bank);
						healCount = 2;
					}
					for (i = 0; i < healCount; ++i)
					{
						u8 target = healBanks[i];
						if (!BATTLER_ALIVE(target) || BATTLER_MAX_HP(target) || IsHealBlocked(target))
							continue;
						gBattleMoveDamage = MathMax(1, GetBaseMaxHP(target) / 16);
						if (gBattleMons[target].hp + gBattleMoveDamage > gBattleMons[target].maxHP)
							gBattleMoveDamage = gBattleMons[target].maxHP - gBattleMons[target].hp;
						gBattleMoveDamage *= -1;
						gBankTarget = target;
						BattleScriptExecute(BattleScript_RattleBellActivates);
						effect++;
					}
					break;
				}

				case ABILITY_RAINDISH:
					if (WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_RAIN_ANY)
					&& AffectedByRain(bank)
					&& !BATTLER_MAX_HP(bank))
					{
						BattleScriptPushCursorAndCallback(BattleScript_RainDishActivates);
						gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 16);
						gBattleMoveDamage *= -1;
						effect++;
					}
					break;

				case ABILITY_DRYSKIN:
					if (WEATHER_HAS_EFFECT)
					{
						if (gBattleWeather & WEATHER_RAIN_ANY && !BATTLER_MAX_HP(bank) && AffectedByRain(bank))
						{
							gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 8);
							gBattleMoveDamage *= -1;
							BattleScriptPushCursorAndCallback(BattleScript_RainDishActivates);
							effect++;
						}
						else if (gBattleWeather & WEATHER_SUN_ANY && AffectedBySun(bank))
						{
							gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 8);
							BattleScriptPushCursorAndCallback(BattleScript_DrySkinDamage);
							effect++;
						}
					}
					break;

				case ABILITY_ICEBODY:
					if (WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_HAIL_ANY) && !BATTLER_MAX_HP(bank))
					{
						gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 16);
						gBattleMoveDamage *= -1;
						BattleScriptExecute(BattleScript_RainDishActivates);
						effect++;
					}
					break;

				case ABILITY_SOLARPOWER:
					if (WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_SUN_ANY)
					&& AffectedBySun(bank))
					{
						gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 8);
						BattleScriptExecute(BattleScript_SolarPowerDamage);
						effect++;
					}
					break;

				case ABILITY_SHEDSKIN:
					if ((gBattleMons[bank].status1 & STATUS1_ANY) && Random() % 3 == 0)
					{
						ClearBankStatus(bank);
						BattleScriptPushCursorAndCallback(BattleScript_AbilityCuredStatusEnd3);
						effect++;
					}
					break;

				case ABILITY_HYDRATION:
					if (WEATHER_HAS_EFFECT && (gBattleWeather & WEATHER_RAIN_ANY)
					&& AffectedByRain(bank)
					&& gBattleMons[bank].status1 & STATUS_ANY)
					{
						ClearBankStatus(bank);
						BattleScriptPushCursorAndCallback(BattleScript_AbilityCuredStatusEnd3);
						effect++;
					}
					break;

				case ABILITY_SHADOWHEAL:
				{
					u8 statusedCount = 0;
        			u32 healAmount;

        			for (u8 i = 0; i < gBattlersCount; i++)
        			{
            			if (BATTLER_ALIVE(i) && (gBattleMons[i].status1 & STATUS1_ANY))
                			statusedCount++;
        			}
        
        			if (statusedCount > 0 && !BATTLER_MAX_HP(bank) && !IsHealBlocked(bank))
        			{
            			healAmount = MathMax(1, (GetBaseMaxHP(bank) * statusedCount) / 16);
                
            			gBattleMoveDamage = healAmount;
            			gBattleMoveDamage *= -1;
            
            			gBankAttacker = bank;
            			gBattleScripting.bank = bank;
            
            			BattleScriptPushCursorAndCallback(BattleScript_ShadowHealActivates);
            			effect++;
        			}
					break;
				}

				case ABILITY_LEYLINEGUARD:
					//地脉恒护：回合结束回复最大HP的1/8（复用雨盘回血脚本）
					if (!BATTLER_MAX_HP(bank) && !IsHealBlocked(bank))
					{
						gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 8);
						gBattleMoveDamage *= -1;
						BattleScriptPushCursorAndCallback(BattleScript_RainDishActivates);
						effect++;
					}
					break;

				case ABILITY_HEALER:
					if (IS_DOUBLE_BATTLE
					&& BATTLER_ALIVE(PARTNER(bank))
					&& gBattleMons[PARTNER(bank)].status1
					&& Random() % 100 < 50)
					{
						gEffectBank = PARTNER(bank);
						ClearBankStatus(gEffectBank);
						BattleScriptPushCursorAndCallback(BattleScript_Healer);
						effect++;
					}
					break;

				case ABILITY_SPEEDBOOST:
					if (STAT_STAGE(bank, STAT_SPEED) < STAT_STAGE_MAX && gDisableStructs[bank].isFirstTurn != 2)
					{
						gBattleMons[bank].statStages[STAT_SPEED - 1]++;
						QueueOpportunistCopies(bank, STAT_SPEED, 1);
						gBattleScripting.statChanger = STAT_SPEED | INCREASE_1;
						gBattleScripting.animArg1 = 0x11;
						gBattleScripting.animArg2 = 0;
						PREPARE_STAT_BUFFER(gBattleTextBuff1, STAT_SPEED);
						PREPARE_STAT_ROSE(gBattleTextBuff2);
						BattleScriptPushCursorAndCallback(BattleScript_AttackerAbilityStatRaiseEnd3);
						effect++;
					}
					break;

				case ABILITY_MOODY: ;
					u8 statToRaise = 0;
					u8 statToLower = 0;
					const u8* scriptPtr;

					if (MainStatsMinned(bank))
					{	//Raise One Stat
						statToRaise = RandRange(STAT_ATK, STAT_SPDEF + 1); //Attack, Defense, Sp. Atk, Sp.Def, Speed
						gBattleScripting.statChanger = statToRaise | INCREASE_2;
						scriptPtr = BattleScript_MoodySingleStat;
					}
					else if (MainStatsMaxed(bank))
					{	//Lower One Stat
						statToLower = RandRange(STAT_ATK, STAT_SPDEF + 1); //Attack, Defense, Sp. Atk, Sp.Def, Speed
						gBattleScripting.statChanger = statToLower | DECREASE_1;
						scriptPtr = BattleScript_MoodySingleStat;
					}
					else
					{	//Raise One Stat and Lower Another
						if (!(AllMainStatsButOneAreMinned(bank)))
						{	//At least two non min stats
							do
							{
								statToRaise = RandRange(STAT_ATK, STAT_SPDEF + 1); //Attack, Defense, Sp. Atk, Sp.Def, Speed
							} while (STAT_STAGE(bank, statToRaise) == STAT_STAGE_MAX);
						}
						else
						{	//If all stats but one are at min, then raise one of the min ones so the
							//non min one canned be lowered.
							do
							{
								statToRaise = RandRange(STAT_ATK, STAT_SPDEF + 1); //Attack, Defense, Sp. Atk, Sp.Def, Speed
							} while (STAT_STAGE(bank, statToRaise) != 0);
						}

						do
						{
							statToLower = RandRange(STAT_ATK, STAT_SPDEF + 1); //Attack, Defense, Sp. Atk, Sp.Def, Speed
						} while (statToLower == statToRaise || STAT_STAGE(bank, statToLower) == 0);

						gBattleScripting.statChanger = statToRaise | INCREASE_2;
						gBattleCommunication[MOVE_EFFECT_BYTE] = statToLower; //Save stat to lower in move effect byte
						scriptPtr = BattleScript_MoodyRegular;
					}

					BattleScriptPushCursorAndCallback(scriptPtr);
					effect++;
					break;

				case ABILITY_BADDREAMS:
					if (IsAffectedByBadDreams(FOE(bank))
					|| (IS_DOUBLE_BATTLE && IsAffectedByBadDreams(PARTNER(FOE(bank)))))
					{
						gBankTarget = FOE(bank);
						BattleScriptPushCursorAndCallback(BattleScript_BadDreams);
						++effect;
					}
					break;

				case ABILITY_TRUANT:
					if (!(gBattleMons[bank].status1 & STATUS1_SLEEP))
						gDisableStructs[bank].truantCounter ^= 1;
					else
						gDisableStructs[bank].truantCounter = 0; //Being asleep resets the Truant counter
					break;

				case ABILITY_HARVEST:
					if (gItems[(SAVED_CONSUMED_ITEMS(bank))].pocket == POCKET_BERRY_POUCH)
					{
						if (WEATHER_HAS_EFFECT && gBattleWeather & WEATHER_SUN_ANY && AffectedBySun(bank))
						{
							//100% chance
						}
						else //No Sun
						{
							if (Random() % 100 < 50)
								break;
						}

						BattleScriptPushCursorAndCallback(BattleScript_Harvest);
						++effect;
					}
					break;

				case ABILITY_CUDCHEW:
					if (gNewBS->CudChewCounter[bank] > 0
					&&  gItems[(SAVED_CONSUMED_ITEMS(bank))].pocket == POCKET_BERRY_POUCH)
					{
						if (--gNewBS->CudChewCounter[bank] == 0) //Re-eat the berry at the end of the next turn
						{
							if (CanCudChewReEatBerry(bank)) //官方：无法受到该树果影响则不发动
							{
								BattleScriptPushCursorAndCallback(BattleScript_CudChew);
								++effect;
							}
							//无法受影响时本次机会作废（计数已归零）
						}
					}
					else
						gNewBS->CudChewCounter[bank] = 0; //Last consumed item is no longer a berry - cancel the re-eat
					break;

				case ABILITY_PICKUP: ;
					//官方: 同回合内对手与同伴均消耗了道具时, 优先捡对手的道具
					u8 itemBank = 0xFF;

					for (int i = gBattlersCount - 1; i >= 0; --i) //从堆栈顶(最新消耗)往下找
					{
						u8 stackBank = gNewBS->pickupStack[i];
						if (stackBank == 0xFF)
							continue;
						if ((stackBank == FOE(bank) || (IS_DOUBLE_BATTLE && stackBank == FOE(PARTNER(bank))))
						&& CONSUMED_ITEMS(stackBank))
						{
							itemBank = stackBank;
							break;
						}
					}

					if (itemBank == 0xFF) //对手本回合未消耗道具, 按消耗顺序取最新的
						itemBank = GetTopOfPickupStackNotIncludingBank(bank);

					if (itemBank != 0xFF && !BATTLER_ALIVE(itemBank)) //同回合昏厥的宝可梦用掉的道具无法捡拾(离场者换入时已清空CONSUMED_ITEMS)
						itemBank = 0xFF;

					if (itemBank != 0xFF)
					{
						RemoveBankFromPickupStack(itemBank);
						if (CONSUMED_ITEMS(itemBank)) //This shouldn't be empty but just in case
						{
							gBattleMons[bank].item = CONSUMED_ITEMS(itemBank);
							EmitSetMonData(0, REQUEST_HELDITEM_BATTLE, 0, 2, &gBattleMons[bank].item);
							MarkBufferBankForExecution(bank);
							gLastUsedItem = CONSUMED_ITEMS(itemBank);
							CONSUMED_ITEMS(itemBank) = 0;
							RecordItemEffectBattle(bank, ITEM_EFFECT(bank));
							BattleScriptPushCursorAndCallback(BattleScript_Pickup);
							++effect;
							break;
						}
					}
					break;

				case ABILITY_SLOWSTART:
					if (gNewBS->SlowStartTimers[bank] > 0 && --gNewBS->SlowStartTimers[bank] == 0)
					{
						gBattleStringLoader = gText_SlowStartEnd;
						BattleScriptPushCursorAndCallback(BattleScript_SwitchInAbilityMsg);
						++effect;
					}
					break;

				case ABILITY_BALLFETCH:
					if (gNewBS->failedThrownPokeBall != ITEM_NONE
					&& SIDE(bank) == B_SIDE_PLAYER
					&& ITEM(bank) == ITEM_NONE)
					{
						gLastUsedItem = ITEM(bank) = gNewBS->failedThrownPokeBall;
						gNewBS->failedThrownPokeBall = ITEM_NONE;

						gActiveBattler = bank;
						EmitSetMonData(0, REQUEST_HELDITEM_BATTLE, 0, 2, &gBattleMons[gActiveBattler].item);
						MarkBufferBankForExecution(gActiveBattler);

						BattleScriptPushCursorAndCallback(BattleScript_BallFetch);
						++effect;
					}
					break;

				case ABILITY_FORECAST:
					effect = CastformDataTypeChange(bank);
					if (effect)
					{
						BattleScriptPushCursorAndCallback(BattleScript_CastformChange);
						gBattleStruct->castformToChangeInto = effect - 1;
					}
					break;
			
				case ABILITY_EMERGENCYEXIT:
				case ABILITY_WIMPOUT:
					if (!(gStatuses3[bank] & (STATUS3_SKY_DROP_ANY))
					&& gNewBS->turnDamageTaken[bank] > 0
					&& gBattleMons[bank].hp <= gBattleMons[bank].maxHP / 2
					&& gBattleMons[bank].hp + gNewBS->turnDamageTaken[bank] > gBattleMons[bank].maxHP / 2) //Fell from end turn damage
					{
						gBattleScripting.bank = gBankSwitching = bank;
						BattleScriptPushCursorAndCallback(BattleScript_EmergencyExitEnd3);
						effect = 1;
					}

					gNewBS->turnDamageTaken[bank] = 0; //Reset to prevent accidental triggering
					break;
				
			}
			}
			break;

		case ABILITYEFFECT_MOVES_BLOCK: // 2
			if (gBankAttacker != bank) //Can't block against self
			{
				u8 popupBank = bank; //特性弹窗显示的宝可梦 (同伴持盾时指向同伴, 见下方盾之防守分支)

				switch (gLastUsedAbility) {
					case ABILITY_SOUNDPROOF:
						if (IsSoundMoveByMon(move, gBankAttacker))
							effect = 1;
						break;

					case ABILITY_BULLETPROOF:
						if (gSpecialMoveFlags[move].gBallBombMoves)
							effect = 1;
                		break;

					case ABILITY_GOODASGOLD:
						if (SPLIT(move) == SPLIT_STATUS
						&& !gSpecialMoveFlags[move].gSpecialWholeFieldMovess
						&& !(gBattleMoves[move].target & MOVE_TARGET_OPPONENTS_FIELD))
							effect = 1;
						break;

					case ABILITY_STEELDEFENSE: //盾之防守: 我方受到的全体攻击招式无效
						if (IsSpreadAttackForSteelDefense(move, gBankAttacker))
							effect = 1;
						break;

					case ABILITY_DAZZLING:
					case ABILITY_ARMORTAIL:
					case ABILITY_QUEENLYMAJESTY: //Cannot use
						if (PriorityCalc(gBankAttacker, ACTION_USE_MOVE, move) > 0
						&& !gSpecialMoveFlags[move].gSpecialWholeFieldMoves
						&& !(gBattleMoves[move].target & MOVE_TARGET_OPPONENTS_FIELD) //Spikes are never affected
						&& (IS_SINGLE_BATTLE || bank != PARTNER(gBankAttacker))) //Partner can still hit
							effect = 2;
						break;

					case ABILITY_TELEPATHY:
						if (IS_DOUBLE_BATTLE
						&& gBankAttacker == PARTNER(bank))
							effect = 1;
						break;
				}

				//盾之防守: 我方任一成员持有即整侧免疫全体攻击招式 (上面的 switch 只查到 bank 自己的特性, 同伴持有也要保护)
				//同伴持有时 bank 自己没有该特性, 无效提示弹窗必须显示同伴的宝可梦与盾之防守
				if (!effect && IsSpreadAttackForSteelDefense(move, gBankAttacker)
				&& IS_DOUBLE_BATTLE && ABILITY(PARTNER(bank)) == ABILITY_STEELDEFENSE)
				{
					effect = 1;
					popupBank = PARTNER(bank);
				}

				if (effect)
				{
					if (gBattleMons[gBankAttacker].status2 & STATUS2_MULTIPLETURNS)
						gHitMarker |= HITMARKER_NO_PPDEDUCT;
					gBattleScripting.bank = popupBank;

					if (effect == 1)
						gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless_PPLoss;
					else
						gBattlescriptCurrInstr = BattleScript_AttackerCantUseMove;
				}
			}
			break;

		case ABILITYEFFECT_MOVES_BLOCK_PARTNER: //0x14
			if (gBankAttacker != PARTNER(bank)) //Can't block against partner
			{
				switch (gLastUsedAbility) {
					case ABILITY_DAZZLING:
					case ABILITY_ARMORTAIL:
					case ABILITY_QUEENLYMAJESTY:
						if (PriorityCalc(gBankAttacker, ACTION_USE_MOVE, move) > 0)
							effect = 1;
						break;
				}

				if (effect)
				{
					if (gBattleMons[gBankAttacker].status2 & STATUS2_MULTIPLETURNS)
						gHitMarker |= HITMARKER_NO_PPDEDUCT;
					gBattleScripting.bank = bank;
					gBattlescriptCurrInstr = BattleScript_AttackerCantUseMove;
				}
			}
			break;

		case ABILITYEFFECT_ABSORBING: // 3
			if (move == MOVE_NONE) break;

			u8 statId = 0;
			gBattleScripting.bank = bank;
			switch (gLastUsedAbility) {
				case ABILITY_VOLTABSORB:
    				if (moveType == TYPE_ELECTRIC)
        				effect = 1;
    				break;

				case ABILITY_EARTHEATER:
    				if (moveType == TYPE_GROUND)
        				effect = 1;
    				break;

				case ABILITY_SOULEATER:
				//噬魂：不受幽灵属性招式影响，受幽灵属性招式攻击时回复最大HP的1/4
    				if (moveType == TYPE_GHOST)
        				effect = 1;
    				break;

				case ABILITY_WATERABSORB:
				case ABILITY_DRYSKIN:
					if (moveType == TYPE_WATER)
						effect = 1;
					break;

				case ABILITY_MOTORDRIVE:
					if (moveType == TYPE_ELECTRIC)
						effect = 2, statId = STAT_SPEED;
					break;

				case ABILITY_LIGHTNINGROD:
					if (moveType == TYPE_ELECTRIC)
						effect = 2, statId = STAT_SPATK;
					break;

				case ABILITY_STORMDRAIN:
					if (moveType == TYPE_WATER)
						effect = 2, statId = STAT_SPATK;
					break;

				case ABILITY_SAPSIPPER:
					if (moveType == TYPE_GRASS)
						effect = 2, statId = STAT_ATK;
					break;

				case ABILITY_WELLBAKEDBODY:
					if (moveType == TYPE_FIRE)
						effect = 4, statId = STAT_DEF;
					break;

				case ABILITY_WINDRIDER:
					if (gSpecialMoveFlags[move].gWindMoves && !AirCurrentActive()) //乱流下失效
						effect = 2, statId = STAT_ATK;
					break;

				case ABILITY_NIGHTVISIONEYE:
					if (moveType == TYPE_GHOST || moveType == TYPE_DARK)
						effect = 2, statId = STAT_ACC;
					break;

				case ABILITY_SILENTGRUDGE:
					if (IsSoundMoveByMon(move, gBankAttacker))
						effect = 2, statId = STAT_SPATK;
					break;

				case ABILITY_FLASHFIRE:
					if (moveType == TYPE_FIRE)
						effect = 3;
					break;
			}

			switch (effect) {
				case 1: // Restore HP ability
					if (BATTLER_MAX_HP(bank) || IsHealBlocked(bank))
					{
						if ((gProtectStructs[gBankAttacker].notFirstStrike))
							gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless;
						else
							gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless_PPLoss;
					}
					else
					{
						if (gProtectStructs[gBankAttacker].notFirstStrike)
							gBattlescriptCurrInstr = BattleScript_MoveHPDrain;
						else
							gBattlescriptCurrInstr = BattleScript_MoveHPDrain_PPLoss;

						gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 4);
						gBattleMoveDamage *= -1;
					}
					break;

				case 2: // Boost Stat ability
					if (gBattleMons[bank].statStages[statId - 1] >= STAT_STAGE_MAX)
					{
						if ((gProtectStructs[gBankAttacker].notFirstStrike))
							gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless;
						else
							gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless_PPLoss;
					}
					else
					{
						if (gProtectStructs[gBankAttacker].notFirstStrike)
							gBattlescriptCurrInstr = BattleScript_MoveStatDrain;
						else
							gBattlescriptCurrInstr = BattleScript_MoveStatDrain_PPLoss;

						gBattleScripting.statChanger = statId | INCREASE_1;
					}
					break;

				case 4: // 提升 2 级能力
					if (gBattleMons[bank].statStages[statId - 1] >= STAT_STAGE_MAX)
					{
						if ((gProtectStructs[gBankAttacker].notFirstStrike))
							gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless;
						else
							gBattlescriptCurrInstr = BattleScript_MonMadeMoveUseless_PPLoss;
					}
					else
					{
						if (gProtectStructs[gBankAttacker].notFirstStrike)
							gBattlescriptCurrInstr = BattleScript_MoveStatDrain;
						else
							gBattlescriptCurrInstr = BattleScript_MoveStatDrain_PPLoss;

						gBattleScripting.statChanger = statId | INCREASE_2;
					}
					break;

				case 3: //Flash Fire
					if (!(gBattleResources->flags->flags[bank] & RESOURCE_FLAG_FLASH_FIRE))
						gBattleCommunication[MULTISTRING_CHOOSER] = 0;
					else
						gBattleCommunication[MULTISTRING_CHOOSER] = 1;

					if (gProtectStructs[gBankAttacker].notFirstStrike)
						gBattlescriptCurrInstr = BattleScript_FlashFireBoost;
					else
						gBattlescriptCurrInstr = BattleScript_FlashFireBoost_PPLoss;
			}

			break;
		case ABILITYEFFECT_CONTACT: //After being hit by a move. Not necessarilly contact.
			gBattleScripting.bank = bank;

			switch (gLastUsedAbility)
			{
			case ABILITY_COLORCHANGE:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& move != MOVE_STRUGGLE
    			&& SPLIT(move) != SPLIT_STATUS
    			&& !IsOfType(bank, moveType)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
    			&& !SheerForceCheck()
    			&& gMultiHitCounter <= 1
    			&& !IsTerastallized(bank))
    			{
        			SET_BATTLER_TYPE(bank, moveType);
        			PREPARE_TYPE_BUFFER(gBattleTextBuff1, moveType);
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_AbilityChangedTypeContact;
        			effect++;
    			}
    			break;

			case ABILITY_ELECTROMORPHOSIS:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank))
    			{
        			gStatuses3[bank] |= STATUS3_CHARGED_UP;
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_ElectromorphosisActivates;
        			gNewBS->ElectroCounter[bank] = TRUE;
        			effect++;
    			}
    			break;

			case ABILITY_SPICYSPRAY:
				if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(gBankAttacker)
    			&& gBankAttacker != bank
				&& CanBeBurned(gBankAttacker, bank, TRUE)) //尊重队友青草守护对草系同伴的保护（与火焰之躯同口径）
    			{
            		gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_BURN;
            		BattleScriptPushCursor();
            		gBattlescriptCurrInstr = BattleScript_AbilityApplySecondaryEffect;
            		gHitMarker |= HITMARKER_IGNORE_SAFEGUARD;
            		effect++;
    			}
				break;
			
			case ABILITY_FRIGIDBODY: // 极寒之躯: 受到招式伤害时冻伤攻击者
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CanBeFrozen(gBankAttacker, bank, TRUE))
				{
					gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_FREEZE;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_AbilityApplySecondaryEffect;
					gHitMarker |= HITMARKER_IGNORE_SAFEGUARD;
					effect++;
				}
				break;

			case ABILITY_SEEDSOWER:
				if (MOVE_HAD_EFFECT
					&& TOOK_DAMAGE(bank)
					&& gBankAttacker != bank)
					{
						effect = TryActivateTerrainAbility(GRASSY_TERRAIN, B_ANIM_GRASSY_SURGE, bank);
						gBattleStringLoader = gText_GrassySurgeGrew;
					}
				break;

			case ABILITY_ROUGHSKIN:
			case ABILITY_IRONBARBS:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& ABILITY(gBankAttacker) != ABILITY_MAGICGUARD
				&& CheckContact(move, gBankAttacker, bank))
				{
					gBattleMoveDamage = MathMax(1, GetBaseMaxHP(gBankAttacker) / 8);
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_RoughSkinActivates;
					effect++;
				}
				break;

			case ABILITY_EFFECTSPORE:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank)
				&& IsAffectedByPowder(gBankAttacker)
				&& Random() % 10 == 0)
				{
					do
					{
						gBattleCommunication[MOVE_EFFECT_BYTE] = Random() & 3;
					} while (gBattleCommunication[MOVE_EFFECT_BYTE] == 0);

					switch (gBattleCommunication[MOVE_EFFECT_BYTE]) {
						case MOVE_EFFECT_SLEEP:
							if (CanBePutToSleep(gBankAttacker, bank, TRUE))
								++effect;
							break;
						case MOVE_EFFECT_POISON:
							if (CanBePoisoned(gBankAttacker, bank, TRUE))
								++effect;
							break;
						case MOVE_EFFECT_BURN: //Gets changed to Paralysis
							gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_PARALYSIS;
							if (CanBeParalyzed(gBankAttacker, bank, TRUE))
								++effect;
							break;
					}

					if (effect)
					{
						gBattleCommunication[MOVE_EFFECT_BYTE] |= MOVE_EFFECT_AFFECTS_USER;
						BattleScriptPushCursor();
						gBattlescriptCurrInstr = BattleScript_AbilityApplySecondaryEffect;
						gHitMarker |= HITMARKER_IGNORE_SAFEGUARD; //Safeguard checked earlier
					}
					else
						gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
				}
				break;

			case ABILITY_AQUAREGEN:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& !BATTLER_MAX_HP(bank)
				&& !IsHealBlocked(bank))
				{
					gBattleMoveDamage = MathMax(1, GetBaseMaxHP(bank) / 16);
        			gBattleMoveDamage *= -1;
					BattleScriptPushCursorAndCallback(BattleScript_RainDishActivatesS);
        			effect++;
				}
				break;

			case ABILITY_TOXICDEBRIS:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gBankAttacker != bank
				&& SPLIT(move) == SPLIT_PHYSICAL
				&& gSideTimers[gBankAttacker].tspikesAmount < 2)
				{
					gSideStatuses[gBankAttacker] |= SIDE_STATUS_SPIKES;
					gSideTimers[gBankAttacker].tspikesAmount++;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_ToxicDebrisActivates;
					effect++;
				}
				break;

			case ABILITY_POISONPOINT:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank)
				&& CanBePoisoned(gBankAttacker, bank, TRUE)
				&& umodsi(Random(), 3) == 0)
				{
					gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_POISON;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_AbilityApplySecondaryEffect;
					gHitMarker |= HITMARKER_IGNORE_SAFEGUARD; // Safeguard checked earlier
					effect++;
				}
				break;

			case ABILITY_STATIC:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank)
				&& CanBeParalyzed(gBankAttacker, bank, TRUE)
				&& umodsi(Random(), 3) == 0)
				{
					gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_PARALYSIS;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_AbilityApplySecondaryEffect;
					gHitMarker |= HITMARKER_IGNORE_SAFEGUARD; //Safeguard checked earlier
					effect++;
				}
				break;

			case ABILITY_FLAMEBODY:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank)
				&& CanBeBurned(gBankAttacker, bank, TRUE)
				&& umodsi(Random(), 3) == 0)
				{
					gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_BURN;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_AbilityApplySecondaryEffect;
					gHitMarker |= HITMARKER_IGNORE_SAFEGUARD; //Safeguard checked earlier
					effect++;
				}
				break;

			case ABILITY_CUTECHARM:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank)
				&& umodsi(Random(), 3) == 0
				&& ABILITY(gBankAttacker) != ABILITY_OBLIVIOUS
				&& ABILITY(gBankAttacker) != ABILITY_AROMAVEIL
				&& !(IS_DOUBLE_BATTLE && ABILITY(PARTNER(gBankAttacker)) == ABILITY_AROMAVEIL)
				&& GetGenderFromSpeciesAndPersonality(speciesAtk, pidAtk) != GetGenderFromSpeciesAndPersonality(speciesDef, pidDef)
				&& !(gBattleMons[gBankAttacker].status2 & STATUS2_INFATUATION)
				&& GetGenderFromSpeciesAndPersonality(speciesAtk, pidAtk) != MON_GENDERLESS
				&& GetGenderFromSpeciesAndPersonality(speciesDef, pidDef) != MON_GENDERLESS)
				{
					gBattleMons[gBankAttacker].status2 |= STATUS2_INFATUATED_WITH(gBankTarget);
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_CuteCharmActivates;
					effect++;
				}
				break;

			case ABILITY_JUSTIFIED:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& moveType == TYPE_DARK
				&& gBattleMons[bank].statStages[STAT_ATK - 1] < 12)
				{
					gBattleScripting.statChanger = STAT_ATK | INCREASE_1;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
					effect++;
				}
				break;

			case ABILITY_RATTLED:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& (moveType == TYPE_DARK || moveType == TYPE_BUG || moveType == TYPE_GHOST)
				&& gBattleMons[bank].statStages[STAT_SPEED - 1] < 12)
				{
					gBattleScripting.statChanger = STAT_SPEED | INCREASE_1;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
					effect++;
				}
				break;

			case ABILITY_ANGERSHELL:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
    			&& gBattleMons[bank].hp <= gBattleMons[bank].maxHP / 2
    			&& gBattleMons[bank].hp + gHpDealt > gBattleMons[bank].maxHP / 2 // HP fell below half
    			&& AngerShellStatsCheck(bank))
    			{
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_AngerShellActivates;
        			effect++;
    			}
    			break;

			case ABILITY_BROKENCLAW:
                if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
    			&& gBattleMons[bank].hp <= gBattleMons[bank].maxHP / 2
    			&& gBattleMons[bank].hp + gHpDealt > gBattleMons[bank].maxHP / 2
				&& !(gBattleMons[bank].status2 & STATUS2_SUBSTITUTE))
				{
					gBankTarget = bank;
					BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_BrokenClawSubstitute;
            		effect++;
				}
                break;

			case ABILITY_WEAKARMOR:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
    			&& CalcMoveSplit(gCurrentMove, gBankAttacker, bank) == SPLIT_PHYSICAL
    			&& (STAT_STAGE(bank, STAT_SPEED) < STAT_STAGE_MAX || STAT_STAGE(bank, STAT_DEF) > STAT_STAGE_MIN))
    			{
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_WeakArmorActivates;
        			effect++;
    			}
    			break;

			case ABILITY_CURSEDBODY:
				if (umodsi(Random(), 3) == 0
				&& MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& gBattleMoves[gCurrentMove].effect != EFFECT_FUTURE_SIGHT //Can never be disabled
				&& ABILITY(gBankAttacker) != ABILITY_AROMAVEIL
				&& !(IS_DOUBLE_BATTLE && ABILITY(PARTNER(gBankAttacker)) == ABILITY_AROMAVEIL))
				{
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_CursedBodyActivates;
					effect++;
				}
				break;

			case ABILITY_MUMMY:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank))
				{
					switch (ABILITY(gBankAttacker)) {
						case ABILITY_MUMMY:
						case ABILITY_ASONEICERIDER:
						case ABILITY_ASONESHADOWRIDER:
						case ABILITY_BATTLEBOND:
						case ABILITY_COMATOSE:
						case ABILITY_COMMANDER:
						case ABILITY_DISGUISE:
						case ABILITY_NINECOLOR:
						case ABILITY_GULPMISSILE:
						case ABILITY_MULTITYPE:
						case ABILITY_POWERCONSTRUCT:
						case ABILITY_RKSSYSTEM:
						case ABILITY_SCHOOLING:
						case ABILITY_SHIELDSDOWN:
						case ABILITY_STANCECHANGE:
						case ABILITY_ICEFACE:
						case ABILITY_TERASHIFT:
						case ABILITY_ZENMODE:
						case ABILITY_PROTOSYNTHESIS:
						case ABILITY_QUARKDRIVE:
						case ABILITY_ORICHALCUMPULSE:
						case ABILITY_HADRONENGINE:
						case ABILITY_ZEROTOHERO:
							break;
						default:
							BattleScriptPushCursor();
							gBattlescriptCurrInstr = BattleScript_MummyActivates;
							effect++;
							break;
					}
				}
				break;

			case ABILITY_LINGERINGAROMA:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank))
				{
					switch (ABILITY(gBankAttacker)) {
						case ABILITY_LINGERINGAROMA:
						case ABILITY_MUMMY: //木乃伊不会被传染
						case ABILITY_ASONEICERIDER:
						case ABILITY_ASONESHADOWRIDER:
						case ABILITY_BATTLEBOND:
						case ABILITY_COMATOSE:
						case ABILITY_COMMANDER:
						case ABILITY_DISGUISE:
						case ABILITY_GULPMISSILE:
						case ABILITY_MULTITYPE:
						case ABILITY_POWERCONSTRUCT:
						case ABILITY_RKSSYSTEM:
						case ABILITY_SCHOOLING:
						case ABILITY_SHIELDSDOWN:
						case ABILITY_STANCECHANGE:
						case ABILITY_ICEFACE:
						case ABILITY_TERASHIFT:
						case ABILITY_ZENMODE:
						case ABILITY_PROTOSYNTHESIS:
						case ABILITY_QUARKDRIVE:
						case ABILITY_ORICHALCUMPULSE:
						case ABILITY_HADRONENGINE:
						case ABILITY_ZEROTOHERO:
						case ABILITY_NINECOLOR:
							break;
						default:
							BattleScriptPushCursor();
							gBattlescriptCurrInstr = BattleScript_LingeringAromaActivates;
							effect++;
							break;
					}
				}
				break;

			case ABILITY_WANDERINGSPIRIT:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& (BATTLER_ALIVE(gBankAttacker) || BATTLER_ALIVE(bank))
				&& gBankAttacker != bank
				&& *GetAbilityLocation(gBankAttacker) != gLastUsedAbility //Don't swap same Ability
				&& CheckContact(move, gBankAttacker, bank))
				{
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_WanderingSpiritActivates;
					effect++;
					break;
				}
				break;

			case ABILITY_ANGERPOINT:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gCritMultiplier > BASE_CRIT_MULTIPLIER
				&& BATTLER_ALIVE(bank)
				&& gBattleMons[bank].statStages[STAT_ATK - 1] < 12)
				{
					gBattleMons[bank].statStages[STAT_ATK - 1] = 12;
					PREPARE_STAT_BUFFER(gBattleTextBuff1, STAT_ATK);
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_AngerPointActivates;
					effect++;
				}
				break;

			case ABILITY_AFTERMATH:
				if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(gBankAttacker)
    			&& gBankAttacker != bank
    			&& ABILITY(gBankAttacker) != ABILITY_MAGICGUARD
    			&& CheckContact(move, gBankAttacker, bank)
    			&& !ABILITY_ON_FIELD(ABILITY_DAMP)
    			&& !BATTLER_ALIVE(bank))
    			{
        			gBattleMoveDamage = MathMax(1, GetBaseMaxHP(gBankAttacker) / 4);
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_RoughSkinActivates;
        			effect++;
    			}
    			break;

			case ABILITY_MEMENTOPATTERN:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& SIDE(gBankAttacker) != SIDE(bank)
				&& gBattleMons[bank].hp == 0)
				{
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_MementoPatternActivates;
					effect++;
				}
				break;

			case ABILITY_NIRVANA:
				// 浴火重生（参考Aftermath）：受到攻击HP归0时立即重生
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gBattleMons[bank].hp == 0
				&& !gNewBS->oncePerBattleAbilityFlags[SIDE(bank)][gBattlerPartyIndexes[bank]])
				{
					u8 i;
					bool8 setSun = FALSE;

					RecordAbilityBattle(bank, gLastUsedAbility);
					gNewBS->oncePerBattleAbilityFlags[SIDE(bank)][gBattlerPartyIndexes[bank]] = TRUE;

					// 解除异常、全能力清零，天气变为大晴天（普通晴天）
					ClearBankStatus(bank);
					for (i = 0; i < BATTLE_STATS_NO - 1; ++i)
						gBattleMons[bank].statStages[i] = 6; //全能力清零

					if (!(gBattleWeather & (WEATHER_SUN_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
					{
						gBattleWeather = (WEATHER_SUN_PERMANENT | WEATHER_SUN_TEMPORARY) & ~(WEATHER_PERMANENT_ANY);
						#ifdef INFINITE_WEATHER
							gWishFutureKnock.weatherDuration = 0;
						#else
							if (ITEM_EFFECT(bank) == ITEM_EFFECT_HEAT_ROCK)
								gWishFutureKnock.weatherDuration = 8;
							else
								gWishFutureKnock.weatherDuration = 5;
						#endif
						gBattleCommunication[MULTISTRING_CHOOSER] = 2; //sun string in gWeatherAbilityStrings
						gBattleScripting.animArg1 = B_ANIM_SUN_CONTINUES;
						setSun = TRUE;
					}

					// 回满HP（从0回复到最大）
					gBattleMoveDamage = -(gBattleMons[bank].maxHP - gBattleMons[bank].hp);
					gBattleScripting.bank = bank;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = setSun ? BattleScript_NirvanaRevive : BattleScript_NirvanaReviveNoWeather;
					effect++;
					break;
				}
				break;

			case ABILITY_SPIKECLAW:	//斗志
				if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
				&& gBattleMons[bank].hp < gBattleMons[bank].maxHP / 3
    			&& gBattleMons[bank].hp + gHpDealt > gBattleMons[bank].maxHP / 3
				&& !IsHealBlocked(bank)) //回复封锁下不触发、不置位一次性标记
    			{
        			u8 side = SIDE(bank);
					u8 partyId = gBattlerPartyIndexes[bank];

					if (!gNewBS->oncePerBattleAbilityFlags[side][partyId])
        			{
        				gNewBS->oncePerBattleAbilityFlags[side][partyId] = TRUE;
        
        				gBattleMoveDamage = -(gBattleMons[bank].maxHP - gBattleMons[bank].hp);
        
        				gBattleScripting.bank = bank;
						BattleScriptPushCursor();
        				gBattlescriptCurrInstr = BattleScript_SpikeClawActivates;
            			effect++;
					}
    			}
    			break;

			case ABILITY_FALLINGCOCONUT:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& ABILITY(gBankAttacker) != ABILITY_MAGICGUARD)
				{
					gBattleMoveDamage = MathMax(1, GetBaseMaxHP(gBankAttacker) / 12);
					gBattleScripting.statChanger = STAT_DEF | DECREASE_1;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_FallingCoconutActivates;
					effect++;
				}
				break;

			case ABILITY_QUICKCHARGE:
			case ABILITY_WINDPOWER:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gSpecialMoveFlags[move].gWindMoves
				&& !AirCurrentActive()) //乱流下充电失效
				{
					gStatuses3[bank] |= STATUS3_CHARGED_UP;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_ElectromorphosisActivates;
					gNewBS->ElectroCounter[bank] = TRUE;
					effect++;
				}
    			break;

			case ABILITY_BERSERK:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBattleMons[bank].hp < gBattleMons[bank].maxHP / 2
    			&& gBattleMons[bank].hp + gHpDealt > gBattleMons[bank].maxHP / 2 // HP fell below half
    			&& STAT_STAGE(bank, STAT_SPATK) < STAT_STAGE_MAX
    			&& !SheerForceCheck())
    			{
        			gBattleScripting.statChanger = STAT_SPATK | INCREASE_1;
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
        			effect++;
    			}
    			break;

			case ABILITY_GOOEY:
			case ABILITY_TANGLINGHAIR:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& CheckContact(move, gBankAttacker, bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& (STAT_CAN_FALL(gBankAttacker, STAT_SPD) || ABILITY(gBankAttacker) == ABILITY_MIRRORARMOR))
				{
					gBattleScripting.statChanger = STAT_SPD | DECREASE_1;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_GooeyActivates;
					effect++;
				}
				break;

			case ABILITY_INNARDSOUT:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(gBankAttacker)
				&& gBankAttacker != bank
				&& ABILITY(gBankAttacker) != ABILITY_MAGICGUARD
				&& !BATTLER_ALIVE(bank))
				{
					gBattleMoveDamage = MathMax(1, gHpDealt);
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_RoughSkinActivates;
					effect++;
				}
				break;

			case ABILITY_STAMINA:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& gBattleMons[bank].statStages[STAT_DEF - 1] < 12)
				{
					gBattleScripting.statChanger = STAT_DEF | INCREASE_1;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
					effect++;
				}
				break;

			case ABILITY_WATERCOMPACTION:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& moveType == TYPE_WATER
				&& gBattleMons[bank].statStages[STAT_DEF - 1] < 12)
				{
					gBattleScripting.statChanger = STAT_DEF | INCREASE_2;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
					effect++;
				}
				break;

			case ABILITY_THERMALEXCHANGE:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
    			&& moveType == TYPE_FIRE
    			&& STAT_STAGE(bank, STAT_ATK) < STAT_STAGE_MAX)
    			{
        			gBattleScripting.statChanger = STAT_ATK | INCREASE_1;
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
        			effect++;
    			}
    			break;

			case ABILITY_STEAMENGINE:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& BATTLER_ALIVE(bank)
    			&& gBankAttacker != bank
    			&& (moveType == TYPE_WATER || moveType == TYPE_FIRE)
    			&& STAT_STAGE(bank, STAT_SPEED) < STAT_STAGE_MAX)
    			{
        			gBattleScripting.statChanger = STAT_SPEED | INCREASE_6;
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_TargetAbilityStatRaise;
        			effect++;
    			}
    			break;

			case ABILITY_ILLUSION:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gStatuses3[bank] & STATUS3_ILLUSION)
				{
					gNewBS->IllusionBroken |= gBitTable[bank];
					gStatuses3[bank] &= ~(STATUS3_ILLUSION);
					gNewBS->disguisedAs[bank] = 0;
					gActiveBattler = bank;
					EmitDataTransfer(0, &gStatuses3[gActiveBattler], 4, &gStatuses3[gActiveBattler]);
					MarkBufferBankForExecution(gActiveBattler);
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_IllusionBroken;
					effect++;
				}
				break;

			case ABILITY_COTTONDOWN:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gBankAttacker != bank
				&& (BATTLER_ALIVE(gBankAttacker)
				 || (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(gBankAttacker)))
				 || (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(bank))))) //At least one mon can be affected
				{
					gBankAttacker = bank;
					gNewBS->intimidateActive = bank + 1;
					gNewBS->cottonDownActive = TRUE;
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_CottonDownActivates;
					effect++;
				}
				break;

			case ABILITY_SANDSPIT:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gBankAttacker != bank
				&& !(gBattleWeather & (WEATHER_SANDSTORM_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
				{
					effect = ActivateWeatherAbility(WEATHER_SANDSTORM_PERMANENT | WEATHER_SANDSTORM_TEMPORARY,
													ITEM_EFFECT_SMOOTH_ROCK, bank, B_ANIM_SANDSTORM_CONTINUES, 1, TRUE);
				}
				else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_SANDSTORM_ANY))
				{
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_WeatherAbilityBlockedByPrimalWeatherRet;
					effect++;
				}
				break;

			case ABILITY_SUNNYDISPOSITION:
    			if (MOVE_HAD_EFFECT
    			&& TOOK_DAMAGE(bank)
    			&& gBankAttacker != bank
    			&& !(gBattleWeather & (WEATHER_SUN_ANY | WEATHER_PRIMAL_ANY | WEATHER_CIRCUS)))
    			{
        			effect = ActivateWeatherAbility(WEATHER_SUN_PERMANENT | WEATHER_SUN_TEMPORARY,
                                        			ITEM_EFFECT_HEAT_ROCK, bank, B_ANIM_SUN_CONTINUES, 2, TRUE);
    			}
    			else if (gBattleWeather & WEATHER_PRIMAL_ANY && !(gBattleWeather & WEATHER_SUN_ANY))
    			{
        			BattleScriptPushCursor();
        			gBattlescriptCurrInstr = BattleScript_WeatherAbilityBlockedByPrimalWeatherRet;
        			effect++;
    			}
    			break;

			case ABILITY_PERISHBODY:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gBankAttacker != bank
				&& CheckContact(move, gBankAttacker, bank))
				{
					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_PerishBody;
					effect++;
				}
				break;

			#if (defined SPECIES_CRAMORANT && defined SPECIES_CRAMORANT_GORGING && defined SPECIES_CRAMORANT_GULPING)
			case ABILITY_GULPMISSILE:
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& gBankAttacker != bank)
				{
					u16 species = GetMonData(GetBankPartyData(bank), MON_DATA_SPECIES2, NULL);
					gBattleMoveDamage = MathMax(1, GetBaseMaxHP(gBankAttacker) / 4);

					if (species == SPECIES_CRAMORANT_GULPING) //Arrokuda
					{
						gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_DEF_MINUS_1;
						effect++;
					}
					else if (species == SPECIES_CRAMORANT_GORGING) //Pikachu
					{
						gBattleCommunication[MOVE_EFFECT_BYTE] = MOVE_EFFECT_PARALYSIS;
						effect++;
					}

					if (effect)
					{
						DoFormChange(bank, SPECIES_CRAMORANT, TRUE, FALSE, FALSE); //Revert back
						BattleScriptPushCursor();
						gBattlescriptCurrInstr = BattleScript_CramorantSpitPrey;
					}
				}
			#endif
			}

			//怒拳计数：与特性无关，放这里保证任何宝可梦都会结算
			if(MoveInMoveset(MOVE_RAGEFIST, bank))
			{
				if (MOVE_HAD_EFFECT
				&& TOOK_DAMAGE(bank)
				&& BATTLER_ALIVE(bank)
				&& gBankAttacker != bank
				&& (SPLIT(move) == SPLIT_PHYSICAL || SPLIT_SPECIAL)
				&& gNewBS->rageFistCounter[SIDE(bank)][gBattlerPartyIndexes[bank]] < 6)
				{
					gNewBS->rageFistCounter[SIDE(bank)][gBattlerPartyIndexes[bank]]++;
					effect++;
				}
			}
			break;

		case ABILITYEFFECT_IMMUNITY: // 5
			for (bank = 0; bank < gBattlersCount; bank++)
			{
				switch (ABILITY(bank))
				{
				case ABILITY_IMMUNITY:
					if (gBattleMons[bank].status1 & STATUS1_PSN_ANY)
					{
						StringCopy(gBattleTextBuff1, gStatusConditionString_Poison);
						effect = 1;
					}
					break;
				case ABILITY_OWNTEMPO:
					if (gBattleMons[bank].status2 & STATUS2_CONFUSION)
					{
						StringCopy(gBattleTextBuff1, gStatusConditionString_Confusion);
						effect = 2;
					}
					break;
				case ABILITY_LIMBER:
					if (gBattleMons[bank].status1 & STATUS1_PARALYSIS)
					{
						StringCopy(gBattleTextBuff1, gStatusConditionString_Paralysis);
						effect = 1;
					}
					break;
				case ABILITY_INSOMNIA:
				case ABILITY_VITALSPIRIT:
					if (gBattleMons[bank].status1 & STATUS1_SLEEP)
					{
						gBattleMons[bank].status2 &= ~(STATUS2_NIGHTMARE);
						StringCopy(gBattleTextBuff1, gStatusConditionString_Sleep);
						effect = 1;
					}
					break;
				case ABILITY_WATERVEIL:
				case ABILITY_THERMALEXCHANGE:
					if (gBattleMons[bank].status1 & STATUS1_BURN)
					{
						StringCopy(gBattleTextBuff1, gStatusConditionString_Burn);
						effect = 1;
					}
					break;
				case ABILITY_MAGMAARMOR:
					if (gBattleMons[bank].status1 & STATUS1_FREEZE)
					{
						StringCopy(gBattleTextBuff1, gStatusConditionString_Ice);
						effect = 1;
					}
					break;
				case ABILITY_OBLIVIOUS:
					if (gBattleMons[bank].status2 & STATUS2_INFATUATION)
					{
						if (gDisableStructs[bank].tauntTimer)
							StringCopy(gBattleTextBuff1, gStatusConditionString_MentalState);
						else
							StringCopy(gBattleTextBuff1, gStatusConditionString_Love);
						effect = 3;
					}
					else if (gDisableStructs[bank].tauntTimer)
					{
						StringCopy(gBattleTextBuff1, gStatusConditionString_TauntProblem);
						effect = 3;
					}
					break;
				}

				if (effect)
				{
					switch (effect)
					{
					case 1: // status cleared
						gBattleMons[bank].status1 = 0;
						break;
					case 2: // get rid of confusion
						gBattleMons[bank].status2 &= ~(STATUS2_CONFUSION);
						break;
					case 3: // get rid of infatuation and taunt
						gDisableStructs[bank].tauntTimer = 0;
						gBattleMons[bank].status2 &= ~(STATUS2_INFATUATION);
						break;
					}

					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_AbilityCuredStatus;
					gActiveBattler = gBattleScripting.bank = bank;
					EmitSetMonData(0, REQUEST_STATUS_BATTLE, 0, 4, &gBattleMons[gActiveBattler].status1);
					MarkBufferBankForExecution(gActiveBattler);
					return effect;
				}
			}
			break;
		case ABILITYEFFECT_FORECAST: // 6
			break;
		case ABILITYEFFECT_SYNCHRONIZE: // 7
			if (gLastUsedAbility == ABILITY_SYNCHRONIZE
			&& gNewBS->synchronizeTarget[bank] > 0)
			{
				if (bank != gNewBS->synchronizeTarget[bank] - 1) //Didn't status itself
				{
					gHitMarker &= ~(HITMARKER_SYNCHRONISE_EFFECT);
					gBattleStruct->synchronizeMoveEffect &= ~(MOVE_EFFECT_AFFECTS_USER | MOVE_EFFECT_CERTAIN);
					gBattleCommunication[MOVE_EFFECT_BYTE] = gBattleStruct->synchronizeMoveEffect;
					gBattleScripting.bank = bank;

					gNewBS->backupSynchronizeBanks[0] = gBankAttacker;
					gNewBS->backupSynchronizeBanks[1] = gBankTarget;

					gBankAttacker = bank;
					gBankTarget = gNewBS->synchronizeTarget[bank] - 1;
					gNewBS->synchronizeTarget[bank] = 0;

					BattleScriptPushCursor();
					gBattlescriptCurrInstr = BattleScript_SynchronizeActivates;
					gHitMarker |= HITMARKER_IGNORE_SAFEGUARD;
					effect++;
				}

				gNewBS->synchronizeTarget[bank] = 0;
			}
			break;

		case ABILITYEFFECT_INTIMIDATE1: // 9
			break;

		case ABILITYEFFECT_TRACE: // 11
			break;

		case ABILITYEFFECT_INTIMIDATE2: // 10
			break;

		case ABILITYEFFECT_CHECK_OTHER_SIDE: // 12
			side = SIDE(bank);
			for (i = 0; i < gBattlersCount; i++)
			{
				if (SIDE(i) != side && ABILITY(i) == ability)
				{
					gLastUsedAbility = ability;
					effect = i + 1;
				}
			}
			break;
		case ABILITYEFFECT_CHECK_BANK_SIDE: // 13
			side = SIDE(bank);
			for (i = 0; i < gBattlersCount; i++)
			{
				if (SIDE(i) == side && ABILITY(i) == ability)
				{
					gLastUsedAbility = ability;
					effect = i + 1;
				}
			}
			break;
		case ABILITYEFFECT_FIELD_SPORT: // 14
			switch (gLastUsedAbility) {
				case 0xFD:
					effect = IsMudSportActive();
					break;
				case 0xFE:
					effect = IsWaterSportActive();
					break;
				default:
					for (i = 0; i < gBattlersCount; i++)
					{
						if (ABILITY(i) == ability)
						{
							gLastUsedAbility = ability;
							effect = i + 1;
						}
					}
					break;
			}
			break;
		case ABILITYEFFECT_CHECK_ON_FIELD: // 19
			for (i = 0; i < gBattlersCount; i++)
			{
				if (ABILITY(i) == ability && BATTLER_ALIVE(i))
				{
					gLastUsedAbility = ability;
					effect = i + 1;
				}
			}
			break;
		case ABILITYEFFECT_CHECK_FIELD_EXCEPT_BANK: // 15
			for (i = 0; i < gBattlersCount; i++)
			{
				if (ABILITY(i) == ability && i != bank)
				{
					gLastUsedAbility = ability;
					effect = i + 1;
				}
			}
			break;
		case ABILITYEFFECT_COUNT_OTHER_SIDE: // 16
			side = SIDE(bank);
			for (i = 0; i < gBattlersCount; i++)
			{
				if (SIDE(i) != side && ABILITY(i) == ability)
				{
					gLastUsedAbility = ability;
					effect++;
				}
			}
			break;
		case ABILITYEFFECT_COUNT_BANK_SIDE: // 17
			side = SIDE(bank);
			for (i = 0; i < gBattlersCount; i++)
			{
				if (SIDE(i) == side && ABILITY(i) == ability)
				{
					gLastUsedAbility = ability;
					effect++;
				}
			}
			break;
		case ABILITYEFFECT_COUNT_ON_FIELD: // 18
			for (i = 0; i < gBattlersCount; i++)
			{
				if (ABILITY(i) == ability && i != bank)
				{
					gLastUsedAbility = ability;
					effect++;
				}
			}
			break;
		}

	if (effect && caseID < ABILITYEFFECT_CHECK_OTHER_SIDE && gLastUsedAbility != ABILITYEFFECT_SWITCH_IN_WEATHER)
		RecordAbilityBattle(bank, gLastUsedAbility);

	return effect;
}

static u8 CalcMovePowerForForewarn(u16 move)
{
	u8 power;

	if (gBattleMoves[move].effect == EFFECT_0HKO)
	{
		power = 160;
	}
	else
	{
		switch (move) {
			case MOVE_COUNTER:
			case MOVE_METALBURST:
			case MOVE_MIRRORCOAT:
				power = 120;
				break;

			case MOVE_CRUSHGRIP:
			case MOVE_DRAGONRAGE:
			case MOVE_ELECTROBALL:
			case MOVE_ENDEAVOR:
			case MOVE_FINALGAMBIT:
			case MOVE_FLAIL:
			case MOVE_FRUSTRATION:
			case MOVE_GRASSKNOT:
			case MOVE_GYROBALL:
			case MOVE_HEATCRASH:
			case MOVE_HEAVYSLAM:
			case MOVE_HIDDENPOWER:
			case MOVE_LOWKICK:
			case MOVE_NATURALGIFT:
			case MOVE_NIGHTSHADE:
			case MOVE_PSYWAVE:
			case MOVE_RETURN:
			case MOVE_REVERSAL:
			case MOVE_SEISMICTOSS:
			case MOVE_SONICBOOM:
			case MOVE_TRUMPCARD:
			case MOVE_WRINGOUT:
				power = 80;
				break;

			default:
				power = gBattleMoves[move].power;
		}
	}
	return power;
}

const u16 gWeatherAbilityStrings[] =
{
	STRINGID_STARTEDTORAIN, STRINGID_SANDSTORMBREWED, STRINGID_SUNLIGHTGOTBRIGHT, STRINGID_STARTEDHAIL, 0x184
};

static u8 ActivateWeatherAbility(u16 flags, u16 item, u8 bank, u8 animArg, u8 stringIndex, bool8 moveTurn)
{
	#ifdef INFINITE_WEATHER
		gBattleWeather = flags;
		gWishFutureKnock.weatherDuration = 0;
		++item; //So it compiles warning free
	#else
		gBattleWeather = (flags & ~(WEATHER_PERMANENT_ANY)); //Remove any weather permanence
		if (ITEM_EFFECT(bank) == item)
			gWishFutureKnock.weatherDuration = 8;
		else
			gWishFutureKnock.weatherDuration = 5;
	#endif

	gBattleCommunication[MULTISTRING_CHOOSER] = stringIndex;
	gBattleScripting.animArg1 = animArg;

	if (moveTurn)
	{
		BattleScriptPushCursor();
		gBattlescriptCurrInstr = BattleScript_NewWeatherAbilityActivatesCall;
	}
	else
	{
		BattleScriptPushCursorAndCallback(BattleScript_NewWeatherAbilityActivates);
	}

	gBattleScripting.bank = bank;
	return TRUE;
}

static u8 TryActivateTerrainAbility(u8 terrain, u8 anim, u8 bank)
{
	u8 effect = 0;

	if (gBattleTypeFlags & BATTLE_TYPE_BATTLE_CIRCUS && gBattleCircusFlags & BATTLE_CIRCUS_TERRAIN)
		return effect; //Can't be removed

	if (gTerrainType != terrain)
	{
		gTerrainType = terrain;
		#ifdef INFINITE_TERRAIN
			gNewBS->TerrainTimer = 0;
		#else
			if (ITEM_EFFECT(bank) == ITEM_EFFECT_TERRAIN_EXTENDER)
				gNewBS->TerrainTimer = 8;
			else
				gNewBS->TerrainTimer = 5;
		#endif

		switch (terrain) {
			case ELECTRIC_TERRAIN:
				if (ABILITY(bank) == ABILITY_HADRONENGINE)
                    gBattleStringLoader = HadronEngineSetString;
                else
                    gBattleStringLoader = ElectricTerrainSetString;
                break;
			case GRASSY_TERRAIN:
				gBattleStringLoader = GrassyTerrainSetString;
				break;
			case MISTY_TERRAIN:
				gBattleStringLoader = MistyTerrainSetString;
				break;
			case PSYCHIC_TERRAIN:
				gBattleStringLoader = PsychicTerrainSetString;
				break;
		}

		gBattleScripting.animArg1 = anim;
		gBattleScripting.bank = bank;
		*((u32*) gSeedHelper) = (u32) gBattleStringLoader; //Backup String
		BattleScriptPushCursorAndCallback(BattleScript_TerrainFromAbility);
		++effect;
	}
	return effect;
}

static bool8 ImmunityAbilityCheck(u8 bank, u32 status, const u8* string)
{
	if (gBattleMons[bank].status1 & status)
	{
		StringCopy(gBattleTextBuff1, string);
		gBattleMons[bank].status1 = 0;
		gBattleMons[bank].status2 &= ~(STATUS2_NIGHTMARE);
		BattleScriptPushCursorAndCallback(BattleScript_AbilityCuredStatusEnd3);
		gBattleScripting.bank = bank;
		gActiveBattler = bank;
		EmitSetMonData(0, REQUEST_STATUS_BATTLE, 0, 4, &gBattleMons[gActiveBattler].status1);
		MarkBufferBankForExecution(gActiveBattler);
		return TRUE;
	}

	return FALSE;
}

static bool8 CanBeAffectedByIntimidate(u8 bank)
{
	return BATTLER_ALIVE(bank) && !IS_BEHIND_SUBSTITUTE(bank);
}

static bool8 CanBeAffectedByPsyGravity(u8 bank)
{
    u16 species = gBattleMons[bank].species;

	return (BATTLER_ALIVE(bank)
            && !(gStatuses3[bank] & STATUS3_TELEKINESIS)
            && !IsGravityActive()
            && ITEM_EFFECT(bank) != ITEM_EFFECT_IRON_BALL
			&& !gSpecialSpeciesFlags[species].telekinesisBan
            && !(gStatuses3[bank] & (STATUS3_ROOTED | STATUS3_SMACKED_DOWN)));
}

// 意念控制逐目标复检：双打下"或"闸门只保证至少一只有效，
// 脚本对每个目标施加前需单独跳过免疫者（结果写入 MULTISTRING_CHOOSER 供 jumpifbyte 判断）
void CheckPsyGravityTargetCanBeAffected(void)
{
	if (CanBeAffectedByPsyGravity(gBankTarget))
		gBattleCommunication[MULTISTRING_CHOOSER] = 1;
	else
		gBattleCommunication[MULTISTRING_CHOOSER] = 0;
}

static bool8 AllMainStatsButOneAreMinned(bank_t bank)
{
	for (u8 i = STAT_ATK, counter = 0; i <= STAT_SPDEF; ++i) //No Acc of Evsn
	{
		if (STAT_STAGE(bank, i) > 0)
		{
			if (++counter > 1)
				return FALSE;
		}
	}

	return TRUE;
}

void LoadProperAbilityBattleData(void)
{
	if (gNewBS != NULL && gNewBS->tookAbilityFrom[gActiveBattler] != SPECIES_NONE)
		return;
	gBattleMons[gActiveBattler].ability = GetMonAbility(GetBankPartyData(gActiveBattler));
}

void ApplyFlashFireBoost(void)
{
	gBattleResources->flags->flags[gBattleScripting.bank] |= RESOURCE_FLAG_FLASH_FIRE;
}

//Illusion Updates////////////////////////////////////////////////////////////////////////////////////
pokemon_t* UpdateNickForIllusion(pokemon_t* mon)
{
	u8 bank = GetBankFromPartyData(mon);

	if (bank >= 6) //Safety Measure
		return mon;

	return GetIllusionPartyData(bank);
}

u8 UpdatePokeBallForIllusion(u8 bank)
{
	if (IsDynamaxed(bank))
		return BALL_TYPE_DYNAMAX_BALL;

	return GetMonData(GetIllusionPartyData(bank), MON_DATA_POKEBALL, NULL);
}

species_t TryUpdateIllusionYDelta(u8 bank)
{
	if (gStatuses3[bank] & STATUS3_ILLUSION) //So to not interfere with Transform
		return GetIllusionPartyData(bank)->species;

	return SPECIES_NONE;
}

//Ability Pop-Up//////////////////////////////////////////////////////////////////////////////////////
//Credit to the Emerald Battle Engine Upgrade 2.0 by DizzyEgg for the original code.

// for sprite
#define tOriginalX	  data[0]
#define tHide		   data[1]
#define tFrames		 data[2]
#define tRightToLeft	data[3]
#define tBattlerId	  data[4]
#define tIsMain		 data[5]

// for task
#define tSpriteId1	  data[6]
#define tSpriteId2	  data[7]

extern const struct CompressedSpriteSheet gBattleAnimPicTable[];
extern const struct CompressedSpritePalette gBattleAnimPaletteTable[];
extern const u8 Ability_Pop_UpTiles[64 * 64 / 2];

static void SpriteCb_AbilityPopUp(struct Sprite *sprite);
static void Task_FreeAbilityPopUpGfx(u8 taskId);

static const struct OamData sOamData_AbilityPopUp =
{
	.affineMode = ST_OAM_AFFINE_OFF,
	.objMode = ST_OAM_OBJ_NORMAL,
	.shape = SPRITE_SHAPE(64x32),
	.size = SPRITE_SIZE(64x32),
	.priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_AbilityPopUp =
{
	.tileTag = ANIM_TAG_ABILITY_POP_UP,
	.paletteTag = ANIM_TAG_ABILITY_POP_UP,
	.oam = &sOamData_AbilityPopUp,
	.anims = gDummySpriteAnimTable,
	.images = NULL,
	.affineAnims = gDummySpriteAffineAnimTable,
	.callback = SpriteCb_AbilityPopUp
};

#define ABILITY_POP_UP_POS_X_DIFF (64 - 7) //Hide second sprite underneath to gain proper letter spacing
#define ABILITY_POP_UP_POS_X_SLIDE 68

static const s16 sAbilityPopUpCoordsDoubles[MAX_BATTLERS_COUNT][2] =
{
	{29, 80}, // player left
	{202, 19}, // opponent left
	{29, 97}, // player right
	{202, 36}, // opponent right
};

static const s16 sAbilityPopUpCoordsSingles[MAX_BATTLERS_COUNT][2] =
{
	{29, 77}, // player
	{202, 57}, // opponent
};

#define POPUP_WINDOW_WIDTH 8
#define MAX_POPUP_STRING_WIDTH (POPUP_WINDOW_WIDTH * 8)

static u8* AddTextPrinterAndCreateWindowOnAbilityPopUp(const u8* str, s32 x, s32 y, u32 color1, u32 color2, u32 color3, u32* windowId)
{
	u8 color[3] = {color1, color2, color3};
	struct WindowTemplate winTemplate = {0};
	winTemplate.width = POPUP_WINDOW_WIDTH;
	winTemplate.height = 2;

	*windowId = AddWindow(&winTemplate);
	FillWindowPixelBuffer(*windowId, PIXEL_FILL(color1));

	AddTextPrinterParameterized4(*windowId, 0, x, y + 1, 0, 0, color, -1, str);	//y是修改弹窗文本的y坐标，默认为0，修改为1可以让文本位置更居中
	return (u8*)(GetWindowAttribute(*windowId, WINDOW_TILE_DATA));
}

static void TextIntoAbilityPopUp(void *dest, u8 *windowTileData, s32 xTileAmount, bool32 arg3)
{
	CpuCopy32(windowTileData + 256, dest + 256, xTileAmount * 32);
	if (xTileAmount > 0)
	{
		do
		{
			if (arg3)
				CpuCopy32(windowTileData + 16, dest + 16, 16);
			else
				CpuCopy32(windowTileData + 20, dest + 20, 12);
			dest += 32, windowTileData += 32;
			xTileAmount--;
		} while (xTileAmount != 0);
	}
}

static void PrintOnAbilityPopUp(const u8* str, u8* spriteTileData1, u8* spriteTileData2, u32 x1, u32 x2, u32 y, u32 color1, u32 color2, u32 color3)
{
	u32 windowId;
	u8* windowTileData;

	windowTileData = AddTextPrinterAndCreateWindowOnAbilityPopUp(str, x1, y, color1, color2, color3, &windowId);
	TextIntoAbilityPopUp(spriteTileData1, windowTileData, 8, (y <= 1)); //名字(行4..12墨迹)需拷贝窗口行4, 12B/20B 均可但边界不同
	RemoveWindow(windowId);

	u16 width = GetStringWidth(0, str, 0);

	if (width > MAX_POPUP_STRING_WIDTH - 5)
	{
		windowTileData = AddTextPrinterAndCreateWindowOnAbilityPopUp(str, x2 - MAX_POPUP_STRING_WIDTH, y, color1, color2, color3, &windowId);
		TextIntoAbilityPopUp(spriteTileData2, windowTileData, 3, (y <= 1));
		RemoveWindow(windowId);
	}
}

static void PrintBattlerOnAbilityPopUp(u8 battlerId, u8 spriteId1, u8 spriteId2)
{
	int i;
	u8 lastChar;
	(void)lastChar;
	u8* textPtr;
	u8 monName[POKEMON_NAME_LENGTH + 3] = {0};
	u8* nick = GetIllusionPartyData(battlerId)->nickname;

	for (i = 0; i < POKEMON_NAME_LENGTH; ++i)
	{
		monName[i] = nick[i];

		if (nick[i] == 0xFF || i + 1 == POKEMON_NAME_LENGTH) //End of string
			break;
	}

	textPtr = monName + i + 1;

	if (*(textPtr - 1) == 0xFF)
		--textPtr;

	lastChar = *(textPtr - 1);

	//Make the string say "[NAME]'s" instead of "[NAME]"
    
	textPtr[0] = 0x03;  // 中文字符第一字节
	textPtr[1] = 0x0B;  // 中文字符第二字节 ("的")
	textPtr += 2;
	textPtr[0] = EOS;

	PrintOnAbilityPopUp((const u8*) monName,
						(void*)(OBJ_VRAM0) + (gSprites[spriteId1].oam.tileNum * 32),
						(void*)(OBJ_VRAM0) + (gSprites[spriteId2].oam.tileNum * 32),
						5, 0,//文字显示的起始位置
						1,//名字下移 1px (原 0)
						8, 1, 0);//色板：上主体深蓝底(8)，白字(1)，阴影透明(0)——下条为白底墨字
}

static void PrintAbilityOnAbilityPopUp(u32 ability, u16 species, u8 spriteId1, u8 spriteId2)
{
	const u8* abilityName = GetAbilityName(ability, species);

	PrintOnAbilityPopUp(abilityName,
						(void*)(OBJ_VRAM0) + (gSprites[spriteId1].oam.tileNum * 32) + 256,
						(void*)(OBJ_VRAM0) + (gSprites[spriteId2].oam.tileNum * 32) + 256,
						5, 12,//文字显示的起始位置
						4,
						1, 5, 0);
}

#define PIXEL_COORDS_TO_OFFSET(x, y)(			\
/*Add tiles by X*/								\
((y / 8) * 32 * 8)								\
/*Add tiles by X*/								\
+ ((x / 8) * 32)								\
/*Add pixels by Y*/								\
+ ((((y) - ((y / 8) * 8))) * 4)					\
/*Add pixels by X*/								\
+ ((((x) - ((x / 8) * 8)) / 2)))

static const u16 sOverwrittenPixelsTable[][2] =
{
	{PIXEL_COORDS_TO_OFFSET(0, 0), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 1), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 2), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 3), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 4), 5},
	//名字打印上移 1px 后, 16B 拷贝覆盖行4 全宽(x0..31), 左框线行4 需恢复
	{PIXEL_COORDS_TO_OFFSET(0, 4), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 5), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 6), 5},
	{PIXEL_COORDS_TO_OFFSET(0, 7), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 8), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 9), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 10), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 11), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 12), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 13), 8},

	{PIXEL_COORDS_TO_OFFSET(8, 13), 8},
	{PIXEL_COORDS_TO_OFFSET(16, 13), 8},
	{PIXEL_COORDS_TO_OFFSET(24, 13), 8},
	{PIXEL_COORDS_TO_OFFSET(32, 13), 8},
	{PIXEL_COORDS_TO_OFFSET(40, 13), 8},
	{PIXEL_COORDS_TO_OFFSET(48, 13), 8},
	{PIXEL_COORDS_TO_OFFSET(56, 13), 8},

	{PIXEL_COORDS_TO_OFFSET(0, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(8, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(16, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(24, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(32, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(40, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(48, 14), 8},
	{PIXEL_COORDS_TO_OFFSET(56, 14), 8},
	//行15 的 x24..63 已由能力名的白底填充覆盖为原图白色, 不再恢复:
	//否则会连带抹掉能力名顶行(如"盾之防守"中"防守"的最上面一行像素)
	{PIXEL_COORDS_TO_OFFSET(0, 15), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 16), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 17), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 18), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 19), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 20), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 21), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 22), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 23), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 24), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 25), 3},
	{PIXEL_COORDS_TO_OFFSET(0, 26), 3},

//Second Row Of Image
	{PIXEL_COORDS_TO_OFFSET(0, 45), 8},
	{PIXEL_COORDS_TO_OFFSET(0, 46), 8},
	{PIXEL_COORDS_TO_OFFSET(0, 47), 8},
	//{PIXEL_COORDS_TO_OFFSET(0, 48), 8},
	{PIXEL_COORDS_TO_OFFSET(8, 45), 8},
	{PIXEL_COORDS_TO_OFFSET(8, 46), 8},
	{PIXEL_COORDS_TO_OFFSET(8, 47), 8},
	//{PIXEL_COORDS_TO_OFFSET(8, 48), 8},
	{PIXEL_COORDS_TO_OFFSET(16, 45), 8},
	{PIXEL_COORDS_TO_OFFSET(16, 46), 8},
	{PIXEL_COORDS_TO_OFFSET(16, 47), 8},
	//{PIXEL_COORDS_TO_OFFSET(16, 48), 8},
};

static inline void CopyPixels(u8 *dest, const u8 *src, u32 pixelCount)
{
	u32 i = 0;

	if (pixelCount & 1)
	{
		while (pixelCount != 0)
		{
			dest[i] &= ~(0xF);
			dest[i] |= (src[i] & 0xF);
			if (--pixelCount != 0)
			{
				dest[i] &= ~(0xF0);
				dest[i] |= (src[i] & 0xF0);
				pixelCount--;
			}
			i++;
		}
	}
	else
	{
		for (i = 0; i < pixelCount / 2; i++)
			dest[i] = src[i];
	}
}

static void RestoreOverwrittenPixels(u8 *tiles)
{
	u32 i;
	u8 *buffer = Malloc(sizeof(Ability_Pop_UpTiles) * 2);

	CpuCopy32(tiles, buffer, sizeof(Ability_Pop_UpTiles));

	for (i = 0; i < ARRAY_COUNT(sOverwrittenPixelsTable); i++)
	{
		CopyPixels(buffer + sOverwrittenPixelsTable[i][0],
				   Ability_Pop_UpTiles + sOverwrittenPixelsTable[i][0],
				   sOverwrittenPixelsTable[i][1]);
	}

	CpuCopy32(buffer, tiles, sizeof(Ability_Pop_UpTiles));
	Free(buffer);
}

void AnimTask_LoadAbilityPopUp(u8 taskId)
{
	const s16 (*coords)[2];
	u8 spriteId1, spriteId2, battlerPosition, destroyerTaskId;
	ability_t ability = gAbilityPopUpHelper; //Preceded by transfer of proper Ability
	u16 species = gAbilityPopUpSpecies; //Preceded by transfer of proper species

	LoadSpriteSheet((const struct SpriteSheet*) &gBattleAnimPicTable[ANIM_TAG_ABILITY_POP_UP - ANIM_SPRITES_START]);
	LoadSpritePalette((const struct SpritePalette*) &gBattleAnimPaletteTable[ANIM_TAG_ABILITY_POP_UP - ANIM_SPRITES_START]);

	gNewBS->activeAbilityPopUps |= gBitTable[gBattleAnimAttacker];
	battlerPosition = GetBattlerPosition(gBattleAnimAttacker);

	if (IS_DOUBLE_BATTLE)
		coords = sAbilityPopUpCoordsDoubles;
	else
		coords = sAbilityPopUpCoordsSingles;

	if ((battlerPosition & BIT_SIDE) == B_SIDE_PLAYER)
	{
		spriteId1 = CreateSprite(&sSpriteTemplate_AbilityPopUp,
								coords[battlerPosition][0] - ABILITY_POP_UP_POS_X_SLIDE,
								coords[battlerPosition][1], 0);
		spriteId2 = CreateSprite(&sSpriteTemplate_AbilityPopUp,
								coords[battlerPosition][0] - ABILITY_POP_UP_POS_X_SLIDE + ABILITY_POP_UP_POS_X_DIFF,
								coords[battlerPosition][1], 1); //Appears below

		gSprites[spriteId1].tRightToLeft = TRUE;
		gSprites[spriteId2].tRightToLeft = TRUE;
	}
	else
	{
		spriteId1 = CreateSprite(&sSpriteTemplate_AbilityPopUp,
								coords[battlerPosition][0] + ABILITY_POP_UP_POS_X_SLIDE,
								coords[battlerPosition][1], 0);
		spriteId2 = CreateSprite(&sSpriteTemplate_AbilityPopUp,
								coords[battlerPosition][0] + ABILITY_POP_UP_POS_X_SLIDE + ABILITY_POP_UP_POS_X_DIFF,
								coords[battlerPosition][1], 1); //Appears below

		gSprites[spriteId1].tRightToLeft = FALSE;
		gSprites[spriteId2].tRightToLeft = FALSE;
	}

	gSprites[spriteId1].tOriginalX = coords[battlerPosition][0];
	gSprites[spriteId2].tOriginalX = coords[battlerPosition][0] + ABILITY_POP_UP_POS_X_DIFF;
	gSprites[spriteId2].oam.tileNum += (8 * 4); //Second half of pop up

	gNewBS->abilityPopUpIds[gBattleAnimAttacker][0] = spriteId1;
	gNewBS->abilityPopUpIds[gBattleAnimAttacker][1] = spriteId2;

	destroyerTaskId = CreateTask(Task_FreeAbilityPopUpGfx, 5);
	gTasks[destroyerTaskId].tSpriteId1 = spriteId1;
	gTasks[destroyerTaskId].tSpriteId2 = spriteId2;

	gSprites[spriteId1].tIsMain = TRUE;
	gSprites[spriteId1].tBattlerId = gBattleAnimAttacker;
	gSprites[spriteId2].tBattlerId = gBattleAnimAttacker;

	StartSpriteAnim(&gSprites[spriteId1], 0);
	StartSpriteAnim(&gSprites[spriteId2], 0);

	PrintBattlerOnAbilityPopUp(gBattleAnimAttacker, spriteId1, spriteId2);
	PrintAbilityOnAbilityPopUp(ability, species, spriteId1, spriteId2);
	RestoreOverwrittenPixels((void*)(OBJ_VRAM0) + (gSprites[spriteId1].oam.tileNum * 32));

	DestroyAnimVisualTask(taskId);
}

static void SpriteCb_AbilityPopUp(struct Sprite* sprite)
{
	if (!sprite->tHide) // Show
	{
		if (sprite->tIsMain && ++sprite->tFrames == 4)
			PlaySE(0x80); //Also could be 0xBA
		if ((!sprite->tRightToLeft && (sprite->pos1.x -= 4) <= sprite->tOriginalX)
		||   (sprite->tRightToLeft && (sprite->pos1.x += 4) >= sprite->tOriginalX))
		{
			sprite->pos1.x = sprite->tOriginalX;
			sprite->tHide = TRUE;
			sprite->tFrames = 1;
		}
	}
	else // Hide
	{
		if (sprite->tFrames == 0)
		{
			if ((!sprite->tRightToLeft && (sprite->pos1.x += 4) >= sprite->tOriginalX + ABILITY_POP_UP_POS_X_SLIDE + 16)
			||   (sprite->tRightToLeft && (sprite->pos1.x -= 4) <= sprite->tOriginalX - ABILITY_POP_UP_POS_X_SLIDE - 16))
			{
				gNewBS->activeAbilityPopUps &= ~(gBitTable[sprite->tBattlerId]);
				DestroySprite(sprite);
			}
		}
	}
}

static void Task_FreeAbilityPopUpGfx(u8 taskId)
{
	if (!gSprites[gTasks[taskId].tSpriteId1].inUse
		&& !gSprites[gTasks[taskId].tSpriteId2].inUse
		&& !gNewBS->activeAbilityPopUps)
	{
		u8 bank = gSprites[gTasks[taskId].tSpriteId1].tBattlerId;

		gNewBS->abilityPopUpIds[bank][0] = 0;
		gNewBS->abilityPopUpIds[bank][1] = 0;
		FreeSpriteTilesByTag(ANIM_TAG_ABILITY_POP_UP);
		FreeSpritePaletteByTag(ANIM_TAG_ABILITY_POP_UP);
		DestroyTask(taskId);
	}
}

void AnimTask_DestroyAbilityPopUp(u8 taskId)
{
	gSprites[gNewBS->abilityPopUpIds[gBattleAnimAttacker][0]].tFrames = 0;
	gSprites[gNewBS->abilityPopUpIds[gBattleAnimAttacker][1]].tFrames = 0;
	DestroyAnimVisualTask(taskId);
}

void TransferAbilityPopUpHelper(void)
{
	if (gBattleExecBuffer)
	{
		gBattlescriptCurrInstr -= 5;
		return;
	}

	TransferAbilityPopUp(gBattleScripting.bank, CopyAbility(gBattleScripting.bank));
	gLastUsedAbility = gAbilityPopUpHelper;
}

void TransferAbilityPopUpHelperAsTrace(void)
{
	if (gBattleExecBuffer)
	{
		gBattlescriptCurrInstr -= 5;
		return;
	}

	TransferAbilityPopUp(gBattleScripting.bank, ABILITY_TRACE);
}

void TransferAbilityPopUpHelperAsImposter(void)
{
	if (gBattleExecBuffer)
	{
		gBattlescriptCurrInstr -= 5;
		return;
	}

	TransferAbilityPopUp(gBattleScripting.bank, ABILITY_IMPOSTER);
}

void TransferAbilityPopUpHelperAsWanderingSpirit(void)
{
	if (gBattleExecBuffer)
	{
		gBattlescriptCurrInstr -= 5;
		return;
	}

	TransferAbilityPopUp(gBattleScripting.bank, ABILITY_WANDERINGSPIRIT);
}

void TransferAbilityPopUp(u8 bank, ability_t ability)
{
	gActiveBattler = bank;
	gAbilityPopUpHelper = ability;
	SetProperAbilityPopUpSpecies(bank);

	EmitDataTransfer(0, &gAbilityPopUpHelper, 4, &gAbilityPopUpHelper); //Copy u16 Ability and species
	MarkBufferBankForExecution(gActiveBattler);

	//For debug
	gAbilityPopUpSpecies = SPECIES_NONE;
}

void TryRemoveIntimidateAbilityPopUp(void)
{
	if (gNewBS->intimidateActive > 0)
	{
		BattleScriptPushCursor();
		gBattlescriptCurrInstr = SCRIPT_OFFSET(BattleScript_AbilityPopUpRevert, -5);
		gBattleScripting.bank = gNewBS->intimidateActive - 1;
		gNewBS->intimidateActive -= 10; //Intimidate is still active but pop-up is hidden
	}
}

void TryHideActiveAbilityPopUps(void)
{
	for (u8 i = 0; i < gBattlersCount; ++i)
	{
		if (gNewBS->activeAbilityPopUps & gBitTable[i])
		{
			BattleScriptPushCursor();
			gBattlescriptCurrInstr = SCRIPT_OFFSET(BattleScript_AbilityPopUpRevert, -5);
			gBattleScripting.bank = i;
		}
	}
}

void RemoveIntimidateActive(void)
{
	gNewBS->intimidateActive = 0;
}

void RemoveCottonDownActive(void)
{
	gNewBS->cottonDownActive = 0;
}

// Tea Party: 逐个挑选目标，并把要施加的状态存到 gBattleCommunication
void TeaPartyPickNextTarget(void)
{
	u8 teaPartyBank = gBattleCommunication[2];
	u8 start = gBattleCommunication[0];
	gBankAttacker = teaPartyBank;

	for (u8 i = start; i < gBattlersCount; ++i)
	{
		if (i == teaPartyBank || !BATTLER_ALIVE(i))
			continue;

		if (gBattleMons[i].status1 & STATUS1_ANY)
			continue;

		// 1. 收集这个目标能中的状态
		u8 candidates[4];
		u8 candidateCount = 0;

		if (CanBeBurned(i, teaPartyBank, TRUE))
			candidates[candidateCount++] = MOVE_EFFECT_BURN;
		if (CanBePoisoned(i, teaPartyBank, TRUE))
			candidates[candidateCount++] = MOVE_EFFECT_POISON;
		if (CanBeParalyzed(i, teaPartyBank, TRUE))
			candidates[candidateCount++] = MOVE_EFFECT_PARALYSIS;
		if (CanBeFrozen(i, teaPartyBank, TRUE))
			candidates[candidateCount++] = MOVE_EFFECT_FREEZE;

		// 2. 四种都上不了 → 跳过这个目标
		if (candidateCount == 0)
			continue;

		// 3. 从能中的状态里随机挑一个
		u8 moveEffect = candidates[Random() % candidateCount];

		gBattleCommunication[0] = i + 1;   // 下次从下一个 bank 开始
		gBattleCommunication[1] = moveEffect;
		gBankTarget = i;
		gEffectBank = i;
		return;
	}

	gBattleCommunication[0] = 0xFF;         // 结束
}

// 把选中的状态写入 seteffectprimary 读取的字节
void TeaPartyLoadStatusEffect(void)
{
	gBattleCommunication[MOVE_EFFECT_BYTE] = gBattleCommunication[1];
}

void TryReactiveIntimidatePopUp(void)
{
	if (gNewBS->intimidateActive < 0) //Pop-up was hidden due to ability like Clear Body
	{
		BattleScriptPushCursor();
		gBattlescriptCurrInstr = SCRIPT_OFFSET(BattleScript_AbilityPopUp, -5);
		gNewBS->intimidateActive += 10;
		gBattleScripting.bank = gNewBS->intimidateActive - 1;
	}
}

void RestoreFriendlyGestureBank(void)
{
	gBattleScripting.bank = gBattleStruct->intimidateBank;
}

void SetFoeTypeToNormal(void)
{
	u8 target = gBankTarget;
	if (BATTLER_ALIVE(target) && !IsTerastallized(target))
	{
		SET_BATTLER_TYPE(target, TYPE_NORMAL);
		gNewBS->typeVanishedThisTurn[target] = FALSE;
		gBattleCommunication[MULTISTRING_CHOOSER] = 1;
	}
	else
	{
		gBattleCommunication[MULTISTRING_CHOOSER] = 0;
	}
}

void LoadIntimidateBankIntoTarget(void)
{
	if (gNewBS->intimidateActive > 0)
		gBankTarget = gNewBS->intimidateActive - 1;
	else if (gNewBS->intimidateActive < 0)
		gBankTarget = (gNewBS->intimidateActive + 10) - 1;
}

//Switch-in abilities that affect a knocked out target
//after using U-Turn/Volt Switch are delayed until a
//new Pokemon is sent out.
void SetSkipCertainSwitchInAbilities(void)
{
	if (BATTLER_ALIVE(FOE(gBankAttacker)))
		return;

	if (IS_DOUBLE_BATTLE && BATTLER_ALIVE(PARTNER(FOE(gBankAttacker))))
		return;

	//Only set the bit if no enemies are alive on the field
	gNewBS->skipCertainSwitchInAbilities = TRUE;
}
