#pragma once

#include "../global.h"
#include "../pokemon.h"

/**
 * \file mega.h
 * \brief Contains various functions relating to Mega Evolution, as well
 *		  as sprite callbacks for Mega indicators and triggers.
 */

//Exported Functions
const struct Evolution* CanMegaEvolve(u8 bank, bool8 CheckUBInstead);
void TryMegaMoveChange(struct Pokemon* mon, u16 species, u8 bank);
void RevertMegaMoveChange(struct Pokemon* mon);
species_t GetMegaSpecies(u16 species, u16 item, const u16* moves);
species_t GetPrimalSpecies(u16 species, u16 item);
ability_t GetBankMegaFormAbility(u8 megaBank, u8 foe);
const u8* DoMegaEvolution(u8 bank);
const u8* DoPrimalReversion(u8 bank, u8 caseId);
const u8* DoPrimalInstinct(u8 bank, u8 caseId);
void MegaRevert(pokemon_t* mon);
void TryRevertMega(pokemon_t* mon);
bool8 MegaEvolutionEnabled(u8 bank);
bool8 BankMegaEvolved(u8 bank, bool8 checkUB);
bool8 IsMega(u8 bank);
bool8 IsBluePrimal(u8 bank);
bool8 IsRedPrimal(u8 bank);
bool8 IsMegaSpecies(u16 species);
bool8 IsBluePrimalSpecies(u16 species);
bool8 IsRedPrimalSpecies(u16 species);
bool8 IsPrimalSpecies(u16 species);
bool8 IsUltraNecrozma(u8 bank);
bool8 IsUltraNecrozmaSpecies(u16 species);
const u8* GetTrainerName(u8 bank);
u8* TryGetRivalNameByTrainerClass(u8 class);

//Mega进化时招式替换表：{Mega形态, 原招式, 替换后招式}
struct MegaMoveChange
{
	u16 species;
	u16 oldMove;
	u16 newMove;
};
extern const struct MegaMoveChange gMegaMoveChanges[];

//觉醒(Primal Instinct)形态表：{基础形态, 觉醒后形态(公), 觉醒后形态(母)}；公母同形时两项一致，以baseSpecies==SPECIES_NONE结束
struct AwakeningForm
{
	u16 baseSpecies;
	u16 maleSpecies;
	u16 femaleSpecies;
};
extern const struct AwakeningForm gAwakeningFormTable[];
bool8 IsAwakeningFormSpecies(u16 species);
bool8 IsAwakeningFormBank(u8 bank);

//Functions Hooked In
bool8 HasMegaSymbol(u8 bank);
void MegaRetrieveData(void);

//Exported Constants
#define MEGA_EVOLUTION 0xFE // The evolutionary type for Megas

enum MegaEvoVariants
{
	MEGA_VARIANT_STANDARD,
	MEGA_VARIANT_PRIMAL,
	MEGA_VARIANT_WISH, //Rayquaza
	MEGA_VARIANT_ULTRA_BURST, //Necrozma
};
