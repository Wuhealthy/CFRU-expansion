#include "defines.h"
#include "defines_battle.h"
#include "../include/string_util.h"
#include "../include/constants/abilities.h"
#include "../include/constants/pokedex.h"
#include "../include/constants/species.h"

#include "../include/new/ability_tables.h"
#include "../include/new/ability_util.h"
#include "../include/new/battle_util.h"
#include "../include/new/move_tables.h"
#include "../include/new/util.h"

extern const u8 gAbilityNames[][ABILITY_NAME_LENGTH + 1];
extern const u8* gAbilityDescriptions[];

const u8* GetAbilityName(ability_t ability, unusedArg const u16 species)
{
	if (ability >= ABILITIES_COUNT)
		ability = ABILITY_NONE;

	const u8* ptr = gAbilityNames[ability];

	/*if (ptr[3] == 0x8 || ptr[3] == 0x9) //Expanded Ability Names
		ptr = T1_READ_PTR(ptr);*/

	return ptr;
}

const u8* GetAbilityDescription(ability_t ability, unusedArg const u16 species)
{
	if (ability >= ABILITIES_COUNT)
		return gAbilityDescriptions[ABILITY_NONE];

	const u8* desc = gAbilityDescriptions[ability];
	return desc;
}

void CopyAbilityName(u8* dst, ability_t ability, const u16 species)
{
	StringCopy(dst, GetAbilityName(ability, species));
}

// FireRed's summary struct reserves exactly 13 bytes for this field.  Keep the
// full canonical name everywhere else, but always leave room for EOS here so a
// long name cannot run into abilityDescStrBuf.
void CopyAbilityNameForSummary(u8* dst, ability_t ability, const u16 species)
{
	const u8 *src = GetAbilityName(ability, species);
	u32 i;

	for (i = 0; i < 12 && src[i] != EOS; ++i)
		dst[i] = src[i];
	dst[i] = EOS;
}

// The vanilla summary struct reserves exactly 52 bytes for abilityDescStrBuf at
// a fixed offset (the egg page fields follow it), so this mirror copy must stay
// bounded. The BW summary screen prints the full description straight from ROM
// via GetAbilityDescription instead of reading this buffer.
void CopyAbilityDescription(u8* dst, ability_t ability, const u16 species)
{
	const u8* src = GetAbilityDescription(ability, species);
	u32 i;

	for (i = 0; i < 51 && src[i] != EOS; ++i)
		dst[i] = src[i];
	dst[i] = EOS;
}

u16 GetProperAbilityPopUpSpecies(u8 bank)
{
	if (gNewBS->tookAbilityFrom[bank] != SPECIES_NONE)
		return gNewBS->tookAbilityFrom[bank];
	else
		return SPECIES(bank);
}

void SetProperAbilityPopUpSpecies(u8 bank)
{
	gAbilityPopUpSpecies = GetProperAbilityPopUpSpecies(bank);
}

void SetTookAbilityFrom(u8 taker, u8 takenFrom)
{
	if (gNewBS->tookAbilityFrom[takenFrom] != SPECIES_NONE)
		gNewBS->tookAbilityFrom[taker] = gNewBS->tookAbilityFrom[takenFrom]; //Pass along species
	else
		gNewBS->tookAbilityFrom[taker] = SPECIES(takenFrom);
}

void SwapTookAbilityFrom(u8 bank1, u8 bank2)
{
	u16 species1 = GetProperAbilityPopUpSpecies(bank1);
	u16 species2 = GetProperAbilityPopUpSpecies(bank2);

	gNewBS->tookAbilityFrom[bank1] = species2;
	gNewBS->tookAbilityFrom[bank2] = species1;
}

void ResetTookAbilityFrom(u8 bank)
{
	gNewBS->tookAbilityFrom[bank] = SPECIES_NONE;
}

bool8 IsTargetAbilityIgnored(ability_t defAbility, ability_t atkAbility, u16 move)
{
	return IS_MOLD_BREAKER(atkAbility, move) && gSpecialAbilityFlags[defAbility].gMoldBreakerIgnoredAbilities;
}

bool8 IsTargetAbilityIgnoredNoMove(ability_t defAbility, ability_t atkAbility)
{
	return IsMoldBreakerAbility(atkAbility) && gSpecialAbilityFlags[defAbility].gMoldBreakerIgnoredAbilities;
}

bool8 IsTargetItemIgnoredByAbility(u8 bankAtk, u8 bankDef)
{
    (void)bankDef;
	// 检查攻击方是否拥有无视道具的特性，且满足对应条件
    switch (ABILITY(bankAtk))
    {
        case ABILITY_FLOWERBLADE:
            // 花刃：草属性攻击时无视目标道具（仅限出招窗口内，canceller 置位 / cmd49 复位）
            if (gNewBS->ignoreDefenderItems && bankAtk != bankDef)
                return TRUE;
            break;
    }

    return FALSE;
}

bool8 IsClearBodyAbility(ability_t ability)
{
	return ability == ABILITY_CLEARBODY
		#ifdef ABILITY_FULLMETALBODY
		|| ability == ABILITY_FULLMETALBODY
		#endif
		#ifdef ABILITY_WHITESMOKE
		|| ability == ABILITY_WHITESMOKE
		#endif
		|| ability == ABILITY_LEYLINEGUARD //地脉恒护：同恒净之躯家族
		;
}

bool8 IsMoldBreakerAbility(ability_t ability)
{
	return ability == ABILITY_MOLDBREAKER
		|| ability == ABILITY_TURBOBLAZE
		|| ability == ABILITY_TERAVOLT
		|| ability == ABILITY_MYCELIUMMIGHT
		;
}

bool8 IsMoxieAbility(ability_t ability)
{
	switch (ability)
	{
		case ABILITY_MOXIE:
		#ifdef ABILITY_GRIMNEIGH
		case ABILITY_GRIMNEIGH:
		#endif
		#ifdef ABILITY_CHILLINGNEIGH
		case ABILITY_CHILLINGNEIGH:
		#endif
		#ifdef ABILITY_ASONESHADOWRIDER
		case ABILITY_ASONESHADOWRIDER:
		#endif
		#ifdef ABILITY_ASONEICERIDER
		case ABILITY_ASONEICERIDER:
		#endif
		case ABILITY_BEASTBOOST:
		case ABILITY_EELEVATE: //击倒后最高能力项+1(与BEASTBOOST同组处理)
		case ABILITY_SOULHEART:
		case ABILITY_VALIANT: //勇猛: 击倒后攻/特攻/速全+1(与BATTLEBOND同组处理, 每场一次)
		case ABILITY_BATTLEBOND:
			return TRUE;
		default:
			return FALSE;
	}
}

bool8 IsChoiceAbility(ability_t ability)
{
	return ability == ABILITY_GORILLATACTICS;
}

bool8 IsHPAbsorptionAbility(ability_t ability)
{
	switch (ability)
	{
		case ABILITY_WATERABSORB:
		case ABILITY_VOLTABSORB:
			return TRUE;
		default:
			return FALSE;
	}
}

bool8 IsElectricAbsorptionAblity(ability_t ability)
{
	switch (ability)
	{
		case ABILITY_VOLTABSORB:
		case ABILITY_MOTORDRIVE:
		case ABILITY_LIGHTNINGROD:
			return TRUE;
		default:
			return FALSE;
	}
}

bool8 IsPlusMinusAbility(ability_t ability)
{
	switch (ability)
	{
		case ABILITY_PLUS:
		case ABILITY_MINUS:
			return TRUE;
		default:
			return FALSE;
	}
}

bool8 IsMultiscaleAbility(ability_t ability)
{
	switch (ability)
	{
		case ABILITY_MULTISCALE:
		case ABILITY_SHADOWSHIELD:
			return TRUE;
		default:
			return FALSE;
	}
}

bool8 IsPriorityBlockingAbility(ability_t ability)
{
	switch (ability)
	{
		case ABILITY_DAZZLING:
		case ABILITY_ARMORTAIL:
		case ABILITY_QUEENLYMAJESTY:
			return TRUE;
		default:
			return FALSE;
	}
}

u8 GetFujinBoost(u8 bank)
{
    u8 count = 0;
    u8 side = SIDE(bank);
    struct Pokemon* party = (side == B_SIDE_PLAYER) ? gPlayerParty : gEnemyParty;
    u8 partyCount = (side == B_SIDE_PLAYER) ? gPlayerPartyCount : gEnemyPartyCount;
    u8 i;

    // 队伍里每有 1 只电属性宝可梦提升 10% 威力（含持有者自身；倒下照常计入，蛋/空位不算）
    for (i = 0; i < partyCount; i++)
    {
        u16 species = GetMonData(&party[i], MON_DATA_SPECIES, NULL);
        if (species != SPECIES_NONE && species != SPECIES_EGG
        && IsSpeciesOfType(species, TYPE_ELECTRIC))
            ++count;
    }

    return count;
}

bool8 HasNidoqueenInParty(u8 bank)
{
    u8 side = SIDE(bank);
    struct Pokemon* party = (side == B_SIDE_PLAYER) ? gPlayerParty : gEnemyParty;
    u8 partyCount = (side == B_SIDE_PLAYER) ? gPlayerPartyCount : gEnemyPartyCount;
    u8 i;

    for (i = 0; i < partyCount; i++)
    {
        u16 species = GetMonData(&party[i], MON_DATA_SPECIES, NULL);
        if (species != SPECIES_NONE && species != SPECIES_EGG
        && (species == SPECIES_NIDOQUEEN || species == SPECIES_NIDOQUEEN_MEGA))
            return TRUE;
    }

    return FALSE;
}

bool8 IsUnnerveAbility(ability_t ability)
{
	return ability == ABILITY_UNNERVE
		#ifdef ABILITY_ASONESHADOWRIDER
		|| ability == ABILITY_ASONESHADOWRIDER
		#endif
		#ifdef ABILITY_ASONEICERIDER
		|| ability == ABILITY_ASONEICERIDER
		#endif
		;
}

bool8 UnnerveOnOpposingField(u8 bank)
{
	return ABILITY_ON_OPPOSING_FIELD(bank, ABILITY_UNNERVE)
		#ifdef ABILITY_ASONESHADOWRIDER
		|| ABILITY_ON_OPPOSING_FIELD(bank, ABILITY_ASONESHADOWRIDER)
		#endif
		#ifdef ABILITY_ASONEICERIDER
		|| ABILITY_ON_OPPOSING_FIELD(bank, ABILITY_ASONEICERIDER)
		#endif
		;
}

bool8 AbilityIncreasesWildItemChance(ability_t ability)
{
	return ability == ABILITY_COMPOUNDEYES || ability == ABILITY_SUPERLUCK;
}

bool8 AbilityBlocksIntimidate(ability_t ability)
{
	return ability == ABILITY_INNERFOCUS
		|| ability == ABILITY_OWNTEMPO
		|| ability == ABILITY_OBLIVIOUS
		|| ability == ABILITY_SCRAPPY;
}

bool8 AbilityPreventsLoweringAtk(ability_t ability)
{
	return ability == ABILITY_HYPERCUTTER
		|| ability == ABILITY_MIRRORARMOR
		|| ability == ABILITY_HEAVYHAMMER
		|| IsClearBodyAbility(ability);
}

//觉醒力量固定为物理的物种 = 觉醒(Primal Instinct)形态。
//名单与mega.c的gAwakeningFormTable完全一致,复用觉醒表判定,新增觉醒形态时自动生效
bool8 SpeciesHasHiddenPowerPhysicality(unusedArg u16 species)
{
    extern bool8 IsAwakeningFormSpecies(u16 species);
    return IsAwakeningFormSpecies(species);
}

u16 GetDefensiveToOffensiveMove(u16 move)
{
    switch (move)
    {
        case MOVE_COUNTER:
            return MOVE_POWERUPPUNCH;
        case MOVE_RECOVER:
            return MOVE_DRAINPUNCH;
        case MOVE_CURSE:
            return MOVE_RAGEFIST;
        case MOVE_WATERSPORT:
            return MOVE_JETPUNCH;
        default:
            return MOVE_NONE;
    }
}

bool8 AbilityPreventsLoweringStat(ability_t ability, u8 statId)
{
	switch (ability)
	{
		case ABILITY_HYPERCUTTER:
		case ABILITY_HEAVYHAMMER:
			return statId == STAT_STAGE_ATK;
		case ABILITY_BIGPECKS:
			return statId == STAT_STAGE_DEF;
		case ABILITY_KEENEYE:
		case ABILITY_ILLUMINATE:
		case ABILITY_MINDSEYE:
			return statId == STAT_STAGE_ACC;
		default:
			return FALSE;
	}
}

bool8 AbilityRaisesOneStatWhenSomeStatIsLowered(ability_t ability)
{
	return ability == ABILITY_DEFIANT
		|| ability == ABILITY_COMPETITIVE;
}

bool8 IsAffectedBySturdy(ability_t defAbility, u8 bankDef)
{
	return defAbility == ABILITY_STURDY
		&& BATTLER_MAX_HP(bankDef);
}

bool8 IsAffectedByDisguse(unusedArg ability_t defAbility, unusedArg u16 defSpecies, unusedArg u8 moveSplit)
{
	#ifdef SPECIES_MIMIKYU
	if (defAbility == ABILITY_DISGUISE && defSpecies == SPECIES_MIMIKYU)
		return TRUE;
	#endif
	#ifdef SPECIES_EISCUE
	if (defAbility == ABILITY_ICEFACE && defSpecies == SPECIES_EISCUE && moveSplit == SPLIT_PHYSICAL)
		return TRUE;
	#endif

	return FALSE;
}

bool8 IsAffectedByBadDreams(u8 bank)
{
	return BATTLER_ALIVE(bank)
		&& (gBattleMons[bank].status1 & STATUS_SLEEP
		 || ABILITY(FOE(bank)) == ABILITY_COMATOSE)
		&& ABILITY(bank) != ABILITY_MAGICGUARD;
}

bool8 IsTrappedByAbility(u8 bankDef, ability_t trapAbility)
{
	if (!CanBeTrapped(bankDef))
		return FALSE;

	switch (trapAbility)
	{
		case ABILITY_SHADOWTAG:
			return ABILITY(bankDef) != ABILITY_SHADOWTAG; //Shadow Tag's not affected by Shadow Tag
		case ABILITY_ARENATRAP:
			return CheckGrounding(bankDef) == GROUNDED;
		case ABILITY_MAGNETPULL:
			return IsOfType(bankDef, TYPE_STEEL);
		default:
			return FALSE;
	}
}

bool8 IsWhiteSmokeAbility(ability_t ability, unusedArg u16 species)
{
	return ability == ABILITY_WHITESMOKE;
}

bool8 IsVitalSpiritAbility(ability_t ability, unusedArg u16 species)
{
	return ability == ABILITY_VITALSPIRIT;
}

bool8 IsFullMetalBodyAbility(ability_t ability, unusedArg u16 species)
{
	return ability == ABILITY_FULLMETALBODY;
}

bool8 CheckStatusAny(u8 bank)
{
    return (gBattleMons[bank].status1 & STATUS1_ANY);
}

u8 CountFallenMonsOnSide(u8 side)
{
    u8 i;
    u8 count = 0;
    u8 partyCount;

    //Only count mons that fainted during this battle; mons brought into the
    //battle already fainted don't count (per official Supreme Overlord /
    //Last Respects behaviour). Cap is applied by the caller.
    partyCount = (side == B_SIDE_PLAYER) ? gPlayerPartyCount : gEnemyPartyCount;
    for (i = 0; i < partyCount; i++)
    {
        if (gNewBS->fallenPokemonFlags[side][i])
            ++count;
    }

    return count;
}

u8 CountFallenPokemonInParty(u8 bank)
{
    return CountFallenMonsOnSide(SIDE(bank));
}

u8 CountFallenMonsForTrainerParty(u8 bank)
{
    u8 i;
    u8 count = 0;
    u8 firstMonId, lastMonId;
    u8 side = SIDE(bank);

    //多人对战/联机同伴/双对手战只数同一训练家的宝可梦（官方收尾细则：同伴训练家的
    //宝可梦陷入昏厥不增加威力）；普通单打/双打返回全队，行为与按方计数一致
    LoadPartyRange(bank, &firstMonId, &lastMonId);
    for (i = firstMonId; i < lastMonId; i++)
    {
        if (gNewBS->fallenPokemonFlags[side][i])
            ++count;
    }

    return count;
}

void MarkFallenMon(u8 bank)
{
    u8 side = SIDE(bank);
    u8 partyId = gBattlerPartyIndexes[bank];

    gNewBS->fallenPokemonFlags[side][partyId] = TRUE; //Kept even after revival
}

bool8 AngerShellStatsCheck(u8 bank)
{
    return (STAT_STAGE(bank, STAT_ATK) != STAT_STAGE_MAX
         || STAT_STAGE(bank, STAT_SPATK) != STAT_STAGE_MAX
         || STAT_STAGE(bank, STAT_SPEED) != STAT_STAGE_MAX
         || STAT_STAGE(bank, STAT_DEF) > STAT_STAGE_MIN
         || STAT_STAGE(bank, STAT_SPDEF) > STAT_STAGE_MIN);
}
