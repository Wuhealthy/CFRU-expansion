.text
.thumb
.align 2
/*
ability_battle_scripts.s
	battle scripts for specific abilities
*/

.include "../asm_defines.s"
.include "../battle_script_macros.s"

.global BattleScript_OverworldWeatherStarts
.global BattleScript_NewWeatherAbilityActivates
.global BattleScript_NewWeatherAbilityActivatesCall
.global BattleScript_AirLock
.global BattleScript_WeatherAbilityBlockedByPrimalWeather
.global BattleScript_WeatherAbilityBlockedByPrimalWeatherRet
.global BattleScript_StrongWindsWeakenedttack
.global BattleScript_IntimidateActivatesEnd3
.global BattleScript_IntimidateActivatesEnd33
.global BattleScript_IntimidateActivatesEnd333
.global BattleScript_TraceActivates
.global BattleScript_Frisk
.global BattleScript_FriskEnd
.global BattleScript_TerrainFromAbility
.global BattleScript_ImposterActivates
.global BattleScript_AttackerAbilityStatRaiseEnd3
.global BattleScript_NeutralizingGas
.global BattleScript_HospitalityActivates
.global BattleScript_SootheLingScaleActivates
.global BattleScript_SwitchInAbilityMsg
.global BattleScript_CommanderActivates
.global BattleScript_TeraformZeroClear
.global BattleScript_End3
.global BattleScript_AbilityCuredStatus
.global BattleScript_AbilityCuredStatusEnd3
.global BattleScript_StartedSchoolingEnd3
.global BattleScript_StoppedSchoolingEnd3
.global BattleScript_ShieldsDownToCoreEnd3
.global BattleScript_ShieldsDownToMeteorEnd3
.global BattleScript_EmergencyExit
.global BattleScript_AbilityTransformed
.global BattleScript_TransformedEnd2
.global BattleScript_TransformedEnd3

.global BattleScript_RainDishActivates
.global BattleScript_RainDishActivatesS
.global BattleScript_DrySkinDamage
.global BattleScript_SolarPowerDamage
.global BattleScript_Healer
.global BattleScript_ShadowHealActivates
.global BattleScript_MoodySingleStat
.global BattleScript_MoodyRegular
.global BattleScript_BadDreams
.global BattleScript_Harvest
.global BattleScript_Pickup
.global BattleScript_BallFetch
.global BattleScript_EmergencyExitEnd3
.global BattleScript_AttackerCantUseMove
.global BattleScript_FlashFireBoost_PPLoss
.global BattleScript_FlashFireBoost
.global BattleScript_MoveHPDrain_PPLoss
.global BattleScript_MoveHPDrain
.global BattleScript_MonMadeMoveUseless_PPLoss
.global BattleScript_MonMadeMoveUseless
.global BattleScript_MoveStatDrain_PPLoss
.global BattleScript_MoveStatDrain
.global BattleScript_TargetAbilityStatRaise
.global BattleScript_AbilityApplySecondaryEffect
.global BattleScript_RoughSkinActivates
.global BattleScript_VolatileExplosionActivates
.global BattleScript_VolatileExplosion_SetTerrain
.global BattleScript_CuteCharmActivates
.global BattleScript_WeakArmorActivates
.global BattleScript_CursedBodyActivates
.global BattleScript_MummyActivates
.global BattleScript_WanderingSpiritActivates
.global BattleScript_GooeyActivates
.global BattleScript_NeedleGrudgeActivates
.global BattleScript_IllusionBroken
.global BattleScript_IllusionBrokenFaint
.global BattleScript_AngerPointActivates
.global BattleScript_SynchronizeActivates

.global BattleScript_AbilityChangedType
.global BattleScript_AbilityChangedTypeContact
.global BattleScript_DisguiseTookDamage
.global BattleScript_DisguiseTransform
.global BattleScript_IceFaceTookDamage
.global BattleScript_IceFaceTransform
.global MimikyuDisguisedTookDamageString
.global BattleScript_EnduredSturdy
.global BattleScript_Receiver
.global BattleScript_Symbiosis
.global BattleScript_DefiantCompetitive
.global BattleScript_DefiantCompetitiveCall
.global BattleScript_ValiantActivates
.global BattleScript_OpportunistActivates
.global BattleScript_OpportunistActivatesEnd2
.global BattleScript_SoulHeart
.global BattleScript_AbilityNoStatLoss
.global BattleScript_PartnerAbilityNoStatLoss
.global BattleScript_AbilityNoSpecificStatLoss
.global BattleScript_MirrorArmorReflectsIntimidate
.global BattleScript_CastformChange
.global BattleScript_TrickRoomEntryActivates
.global BattleScript_CottonDownActivates
.global BattleScript_PerishBody
.global BattleScript_SturdyPreventsOHKO
.global BattleScript_StickyHoldActivates
.global BattleScript_DampStopsExplosion
.global BattleScript_TookAttack
.global BattleScript_AvoidedMoveWithAbility
.global BattleScript_MimicryTransformed
.global BattleScript_MimicryReturnedToNormal
.global BattleScript_CramorantCatchPrey
.global BattleScript_CramorantSpitPrey

.global BattleScript_AbilityPopUp
.global BattleScript_AbilityPopUpRevert

.global BattleScript_AngerShellActivates
.global BattleScript_CudChew
.global BattleScript_ElectromorphosisActivates
.global BattleScript_ElectromorphosisActivatess
.global BattleScript_HighVoltageCharge
.global BattleScript_IceCrystalPurgeActivates
.global BattleScript_IceCrystalPurgeActivatesRet
.global BattleScript_RevivalActivates
.global BattleScript_NirvanaRevive
.global BattleScript_NirvanaReviveNoWeather
.global BattleScript_RevivalHealActivates
.global BattleScript_TeaPartyActivates
.global BattleScript_FallingCoconutActivates
.global BattleScript_LingeringAromaActivates
.global BattleScript_QuarkDriveActivates
.global BattleScript_QuarkDriveActivates2
.global BattleScript_ProtosynthesisActivates
.global BattleScript_ProtosynthesisActivates2
.global BattleScript_BoosterEnergyActivates
.global BattleScript_DeltaStreamClearsTailwind
.global BattleScript_BrokenClawSubstitute
.global BattleScript_SpikeClawActivates
.global BattleScript_PhantomWallShattered
.global BattleScript_SetPuppetConfusion
.global BattleScript_MoveEffectConfusion
.global BattleScript_ToxicDebrisActivates

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_OverworldWeatherStarts:
	printfromtable gWeatherContinuesStringIds
	waitmessage DELAY_1SECOND
	playanimation2 BANK_ATTACKER ANIM_ARG_1 0x0
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_NewWeatherAbilityActivates:
	call BattleScript_NewWeatherAbilityActivatesCall
	end3

BattleScript_NewWeatherAbilityActivatesCall:
	call BattleScript_AbilityPopUp
	printfromtable gWeatherAbilityStrings
	waitstateatk
	playanimation2 BANK_SCRIPTING ANIM_ARG_1 0x0
	call BattleScript_AbilityPopUpRevert
	call 0x81D92DC @;BattleScript_WeatherFormChanges
	return

@;乱流刮起时若吹散了顺风, 在天气提示后追加「顺风停止了」
BattleScript_DeltaStreamClearsTailwind:
	call BattleScript_AbilityPopUp
	printfromtable gWeatherAbilityStrings
	waitstateatk
	playanimation2 BANK_SCRIPTING ANIM_ARG_1 0x0
	call BattleScript_AbilityPopUpRevert
	setword BATTLE_STRING_LOADER gText_TailwindWoreOff
	printstring 0x184
	waitmessage DELAY_1SECOND
	call 0x81D92DC @;BattleScript_WeatherFormChanges
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AirLock:
	call BattleScript_AbilityPopUp
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	call 0x81D92DC @;BattleScript_WeatherFormChanges
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_WeatherAbilityBlockedByPrimalWeather:
	call BattleScript_WeatherAbilityBlockedByPrimalWeatherRet
	end3

BattleScript_WeatherAbilityBlockedByPrimalWeatherRet:
	call BattleScript_AbilityPopUp
	call BattleScript_TryBlockWeatherWithPrimalWeatherRetSkipPause
	call BattleScript_AbilityPopUpRevert
	return

BattleScript_TryBlockWeatherWithPrimalWeatherRetSkipPause:
	tryblockweatherwithprimalweather RetSkipPause
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_StrongWindsWeakenedttack:
	pause DELAY_HALFSECOND
	setword BATTLE_STRING_LOADER gText_StrongWindsWeakenedAttack
	printstring 0x184
	waitmessage DELAY_1SECOND
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_IntimidateActivatesEnd3:
	call BattleScript_IntimidateActivatesRet
	end3

BattleScript_IntimidateActivatesRet:
	call BattleScript_AbilityPopUp
	setbyte TARGET_BANK 0x0

BS_IntimidateActivatesLoop:
	setstatchanger STAT_ATK | DECREASE_1
	trygetintimidatetarget BattleScript_IntimidateActivatesReturn
	jumpifbehindsubstitute BANK_TARGET IntimidateActivatesLoopIncrement
	statbuffchange STAT_TARGET | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR IntimidateActivatesLoopIncrement
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_IntimidatePrevented
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	jumpifhelditemeffect BANK_TARGET ITEM_EFFECT_ADRENALINE_ORB BattleScript_AdrenalineOrb
	goto IntimidateActivatesLoopIncrement
	
BattleScript_AdrenalineOrb:
	call BattleScript_AdrenalineOrbCall
	goto IntimidateActivatesLoopIncrement

BattleScript_AdrenalineOrbCall:
	setstatchanger STAT_SPD | INCREASE_1
	statbuffchange STAT_TARGET | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR, IntimidateActivatesLoopIncrement
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 IntimidateActivatesLoopIncrement
	playanimation BANK_TARGET ANIM_ITEM_USE 0x0
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	setword BATTLE_STRING_LOADER AdrenalineOrbString
	printstring 0x184
	waitmessage DELAY_1SECOND
	removeitem BANK_TARGET
	return

BattleScript_IntimidatePrevented:
	pause DELAY_HALFSECOND
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND

IntimidateActivatesLoopIncrement:
	jumpifword NOTANDS BATTLE_TYPE BATTLE_DOUBLE BattleScript_IntimidateActivatesReturn
	addbyte TARGET_BANK 0x1
	trygetintimidatetarget BattleScript_IntimidateActivatesReturn
	callasm TryReactiveIntimidatePopUp
	goto BS_IntimidateActivatesLoop

BattleScript_IntimidateActivatesReturn:
	callasm TryRemoveIntimidateAbilityPopUp @;In case the battle scripting bank is changed
	callasm RemoveIntimidateActive
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_IntimidateActivatesEnd33:
	call BattleScript_IntimidateActivatesRet1
	end3

BattleScript_IntimidateActivatesRet1:
	call BattleScript_AbilityPopUp
	setbyte TARGET_BANK 0x0

SSSyrupActivatesLowStatss:
	setstatchanger STAT_DEF | DECREASE_1
	trygetintimidatetarget BattleScript_IntimidateActivatesReturn1
	jumpifbehindsubstitute BANK_TARGET IntimidateActivatesLoopIncrement1
	statbuffchange STAT_TARGET | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR IntimidateActivatesLoopIncrement1
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_IntimidatePrevented1
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	goto IntimidateActivatesLoopIncrement1

BattleScript_IntimidatePrevented1:
	pause DELAY_HALFSECOND
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND

IntimidateActivatesLoopIncrement1:
	jumpifword NOTANDS BATTLE_TYPE BATTLE_DOUBLE BattleScript_IntimidateActivatesReturn1
	addbyte TARGET_BANK 0x1
	trygetintimidatetarget BattleScript_IntimidateActivatesReturn1
	callasm TryReactiveIntimidatePopUp
	goto SSSyrupActivatesLowStatss

BattleScript_IntimidateActivatesReturn1:
	callasm TryRemoveIntimidateAbilityPopUp @;In case the battle scripting bank is changed
	callasm RemoveIntimidateActive
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_IntimidateActivatesEnd333:
	call BattleScript_IntimidateActivatesRet2
	end3

BattleScript_IntimidateActivatesRet2:
	call BattleScript_AbilityPopUp
	setbyte TARGET_BANK 0x0

SSSyrupActivatesLowStats:
	setstatchanger STAT_EVASION | DECREASE_1
	trygetintimidatetarget BattleScript_IntimidateActivatesReturn2
	jumpifbehindsubstitute BANK_TARGET IntimidateActivatesLoopIncrement2
	statbuffchange STAT_TARGET | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR IntimidateActivatesLoopIncrement2
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_IntimidatePrevented2
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	goto IntimidateActivatesLoopIncrement2

BattleScript_IntimidatePrevented2:
	pause DELAY_HALFSECOND
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND

IntimidateActivatesLoopIncrement2:
	jumpifword NOTANDS BATTLE_TYPE BATTLE_DOUBLE BattleScript_IntimidateActivatesReturn2
	addbyte TARGET_BANK 0x1
	trygetintimidatetarget BattleScript_IntimidateActivatesReturn2
	callasm TryReactiveIntimidatePopUp
	goto SSSyrupActivatesLowStats

BattleScript_IntimidateActivatesReturn2:
	callasm TryRemoveIntimidateAbilityPopUp @;In case the battle scripting bank is changed
	callasm RemoveIntimidateActive
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_TraceActivates:
	callasm TransferAbilityPopUpHelperAsTrace
	playanimation BANK_SCRIPTING ANIM_LOAD_ABILITY_POP_UP 0x0
	call BattleScript_AbilityPopUpRevert
	clearspecialstatusbit BANK_SCRIPTING STATUS3_SWITCH_IN_ABILITY_DONE
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_TraceActivate
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	tryactivateswitchinability BANK_SCRIPTING
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_Frisk:
	call BattleScript_AbilityPopUp
	printstring 0x184
	waitmessage DELAY_1SECOND
	callasm TryLoadSecondFriskTargetDoubles
	printstring 0x184
	waitmessage DELAY_1SECOND
	
BattleScript_FriskEnd:
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

.global BattleScript_PastelVeil
BattleScript_PastelVeil:
	call BattleScript_AbilityPopUp
	call BattleScript_PastelVeil_TryHeal @;Check User
	callasm SetScriptingBankPartner @;Swap banks
	call BattleScript_PastelVeil_TryHeal @;Check Partner
	callasm SetScriptingBankPartner @;Revert
	call BattleScript_AbilityPopUpRevert
	end3

BattleScript_PastelVeil_TryHeal:
	jumpiffainted BANK_SCRIPTING .LReturn
	jumpifstatus BANK_SCRIPTING STATUS_POISON_ANY BattleScript_PastelVeil_Heal
	return

BattleScript_PastelVeil_Heal:
	cureprimarystatus BANK_SCRIPTING .LReturn
	printstring 0x164 @;STRINGID_PKMNSXCUREDITSYPROBLEM
	waitmessage DELAY_1SECOND
	refreshhpbar BANK_SCRIPTING
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_TerrainFromAbility:
	call BattleScript_AbilityPopUp
	callasm TransferTerrainData
	waitstateatk
	playanimation2 BANK_SCRIPTING ANIM_ARG_1 0x0
	copyarray BATTLE_STRING_LOADER SEED_HELPER 0x4
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	callasm TryActivateQuarkDrive @;规则7：克充能先于种子发动
	setbyte SEED_HELPER 0
	callasm SeedRoomServiceLooper
	callasm TryActivateMimicry
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_ImposterActivates:
	callasm TransferAbilityPopUpHelperAsImposter
	playanimation BANK_SCRIPTING ANIM_LOAD_ABILITY_POP_UP 0x0
	playanimation BANK_SCRIPTING ANIM_TRANSFORM_ATTACK 0x0
	printfromtable 0x83FE5B4
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	clearspecialstatusbit BANK_SCRIPTING STATUS3_SWITCH_IN_ABILITY_DONE
	tryactivateswitchinability BANK_SCRIPTING
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AttackerAbilityStatRaiseEnd3:
	call BattleScript_AttackerAbilityStatRaise
	end3	
	
BattleScript_AttackerAbilityStatRaise:
	call BattleScript_AbilityPopUp
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printstring 0xD5 @;STRINGID_PKMNSSTATCHANGED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_NeutralizingGas:
	call BattleScript_AbilityPopUp
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	callasm UndoAbilityEffectsForNeutralizingGas
	call 0x81D92DC @;BattleScript_WeatherFormChanges
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_SwitchInAbilityMsg:
	call BattleScript_AbilityPopUp
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
BattleScript_End3:
	end3	

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

@;Tatsugiri entered Dondozo's mouth with Commander. gBankTarget is the Dondozo.
@;Raises the Dondozo's Attack, Defense, Sp. Atk, Sp. Def and Speed by two stages each.
BattleScript_CommanderActivates:
	call BattleScript_AbilityPopUp
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	jumpifstat BANK_TARGET, LESSTHAN, STAT_ATK, STAT_MAX, BattleScript_CommanderStatUp
	jumpifstat BANK_TARGET, LESSTHAN, STAT_DEF, STAT_MAX, BattleScript_CommanderStatUp
	jumpifstat BANK_TARGET, LESSTHAN, STAT_SPATK, STAT_MAX, BattleScript_CommanderStatUp
	jumpifstat BANK_TARGET, LESSTHAN, STAT_SPDEF, STAT_MAX, BattleScript_CommanderStatUp
	jumpifstat BANK_TARGET, EQUALS, STAT_SPD, STAT_MAX, BattleScript_CommanderEnd

BattleScript_CommanderStatUp:
	setbyte STAT_ANIM_PLAYED 0x0
	playstatchangeanimation BANK_TARGET, STAT_ANIM_ATK | STAT_ANIM_DEF | STAT_ANIM_SPD | STAT_ANIM_SPATK | STAT_ANIM_SPDEF, STAT_ANIM_UP | STAT_ANIM_BY_TWO
	setstatchanger STAT_ATK | INCREASE_2
	statbuffchange BANK_TARGET | STAT_BS_PTR, BattleScript_CommanderDef
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_CommanderDef
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

BattleScript_CommanderDef:
	setstatchanger STAT_DEF | INCREASE_2
	statbuffchange BANK_TARGET | STAT_BS_PTR, BattleScript_CommanderSpAtk
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_CommanderSpAtk
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

BattleScript_CommanderSpAtk:
	setstatchanger STAT_SPATK | INCREASE_2
	statbuffchange BANK_TARGET | STAT_BS_PTR, BattleScript_CommanderSpDef
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_CommanderSpDef
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

BattleScript_CommanderSpDef:
	setstatchanger STAT_SPDEF | INCREASE_2
	statbuffchange BANK_TARGET | STAT_BS_PTR, BattleScript_CommanderSpd
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_CommanderSpd
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

BattleScript_CommanderSpd:
	setstatchanger STAT_SPD | INCREASE_2
	statbuffchange BANK_TARGET | STAT_BS_PTR, BattleScript_CommanderEnd
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_CommanderEnd
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

BattleScript_CommanderEnd:
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_TeraformZeroClear:
	call BattleScript_AbilityPopUp
	printstring 0x184
	waitmessage DELAY_1SECOND
	playanimation BANK_ATTACKER ANIM_LOAD_DEFAULT_BG 0x0
	call BattleScript_AbilityPopUpRevert
	end3	

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_HospitalityActivates:
	call BattleScript_AbilityPopUp
	playanimation BANK_TARGET ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_TARGET
    datahpupdate BANK_TARGET
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3	

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_SootheLingScaleActivates:
	call BattleScript_AbilityPopUp
	playanimation BANK_TARGET ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_TARGET
    datahpupdate BANK_TARGET
	setword BATTLE_STRING_LOADER gText_SootheLingScaleActivate
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	cureprimarystatus BANK_TARGET SootheLingScale_End
	printstring 0x164 @;STRINGID_PKMNSXCUREDITSYPROBLEM
	waitmessage DELAY_1SECOND
	refreshhpbar BANK_TARGET
SootheLingScale_End:
	end3

@;响尾铃：回合末回复自身与同伴最大HP的1/16（弹窗在持有者，回血动画/HP更新在目标）
.global BattleScript_RattleBellActivates
BattleScript_RattleBellActivates:
	call BattleScript_AbilityPopUp
	playanimation BANK_TARGET ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_TARGET
	datahpupdate BANK_TARGET
	setword BATTLE_STRING_LOADER gText_RattleBellActivate
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AbilityCuredStatusEnd3:
	call BattleScript_AbilityCuredStatus
	end3
	
BattleScript_AbilityCuredStatus:
	call BattleScript_AbilityPopUp
	printstring 0x164 @;STRINGID_PKMNSXCUREDITSYPROBLEM
	waitmessage DELAY_1SECOND
	refreshhpbar BANK_SCRIPTING
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_StartedSchoolingEnd3:
	call BattleScript_StartedSchoolingRet
	end3

BattleScript_StoppedSchoolingEnd3:
	call BattleScript_StartedSchoolingRet
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_ShieldsDownToCoreEnd3:
	call BattleScript_ShieldsDownToCoreRet
	end3
	
BattleScript_ShieldsDownToMeteorEnd3:
	call BattleScript_ShieldsDownToMeteorRet
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_TransformedEnd2:
	call BattleScript_AbilityTransformed
	end2

BattleScript_TransformedEnd3:
	call BattleScript_AbilityTransformed
	end3

BattleScript_AbilityTransformed:
	call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING ANIM_TRANSFORM 0x0
	waitstateatk
	reloadhealthbar BANK_SCRIPTING
	callasm RefreshFormChangeHealthbox
	setword BATTLE_STRING_LOADER TransformedString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_EmergencyExit:
	jumpifbattletype BATTLE_TRAINER EmergencyExitSwitchBS

EmergencyExitFleeBS:
	getifcantrunfrombattle BANK_SCRIPTING
	jumpifbyte EQUALS BATTLE_COMMUNICATION 0x1 EmergencyExitReturn
	call BattleScript_AbilityPopUp
	copyarray USER_BANK BATTLE_SCRIPTING_BANK 0x1
	printstring 0xA0 @;STRINGID_PKMNFLEDFROMBATTLE
	waitmessage DELAY_1SECOND
	setbyte BATTLE_OUTCOME 0x5 @;Teleported
	end

EmergencyExitSwitchBS:
	jumpifcannotswitch BANK_SWITCHING | ATK4F_DONT_CHECK_STATUSES EmergencyExitReturn
	call BattleScript_AbilityPopUp
	playanimation BANK_SWITCHING ANIM_CALL_BACK_POKEMON 0x0
	callasm MakeSwitchingBankInvisible
	call BattleScript_AbilityPopUpRevert
	openpartyscreen BANK_SWITCHING EmergencyExitReturn
	switchoutabilities BANK_SWITCHING
	waitstateatk
	switchhandleorder BANK_SWITCHING 0x2
	returntoball BANK_SWITCHING
	getswitchedmondata BANK_SWITCHING
	switchindataupdate BANK_SWITCHING
	hpthresholds BANK_SWITCHING
	printstring 0x3
	switchinanim BANK_SWITCHING 0x1
	waitstateatk
	callasm WipeSwitchInEffectsState @;In case Emergency Exit activated because of hazards damage
	switchineffects BANK_SWITCHING
	callasm SetNoMoreMovingThisTurnSwitchingBank @;New Pokemon can't attack after being switched in

EmergencyExitReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_RainDishActivates:
	call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_SCRIPTING
	datahpupdate BANK_SCRIPTING
	printstring 0x133
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_RainDishActivatesS:
	call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_SCRIPTING
	datahpupdate BANK_SCRIPTING
	setword BATTLE_STRING_LOADER gText_AquaRegenHeal
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_DrySkinDamage:
BattleScript_SolarPowerDamage:
	call BattleScript_AbilityPopUp
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG
	graphicalhpupdate BANK_SCRIPTING
	datahpupdate BANK_SCRIPTING
	setword BATTLE_STRING_LOADER HurtByAbilityString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	faintpokemon BANK_SCRIPTING 0x0 0x0
	end3
	
@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_Healer:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER, gText_HealerCuredStatusProblem
	printstring 0x184
	waitmessage DELAY_1SECOND
	refreshhpbar BANK_EFFECT
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_ShadowHealActivates:
    call BattleScript_AbilityPopUp
    playanimation BANK_ATTACKER ANIM_HEALING_SPARKLES 0x0
    orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
    graphicalhpupdate BANK_ATTACKER
    datahpupdate BANK_ATTACKER
    printstring 0x4B
    waitmessage DELAY_1SECOND
    call BattleScript_AbilityPopUpRevert
    end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MoodySingleStat:
	call BattleScript_AbilityPopUp
MoodySkipString:	
	statbuffchange STAT_ATTACKER | STAT_NOT_PROTECT_AFFECTED | STAT_CERTAIN MoodyStatRaiseEnd
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND
MoodyStatRaiseEnd:
	call BattleScript_AbilityPopUpRevert
	end3

BattleScript_MoodyRegular:
	call BattleScript_AbilityPopUp
	statbuffchange STAT_ATTACKER | STAT_NOT_PROTECT_AFFECTED | STAT_CERTAIN MoodyRegularP2
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND
	
MoodyRegularP2:
	callasm LoadMoodyStatToLower
	goto MoodySkipString

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_BadDreams:
	call BattleScript_AbilityPopUp
	call BattleScript_BadDreams_TryHurt
	callasm SetTargetFoePartner
	call BattleScript_BadDreams_TryHurt
	callasm TryHideActiveAbilityPopUps
	end3

BattleScript_BadDreams_TryHurt:
	jumpifstatus BANK_TARGET STATUS_SLEEP BattleScript_BadDreams_Hurt
	jumpifability BANK_TARGET ABILITY_COMATOSE BattleScript_BadDreams_Hurt
	return

BattleScript_BadDreams_Hurt:
	jumpiffainted BANK_TARGET .LReturn
	jumpifability BANK_TARGET ABILITY_MAGICGUARD .LReturn
	setdamagetobankhealthfraction BANK_TARGET 8 0x0 @;1/8 of base HP
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG
	graphicalhpupdate BANK_TARGET
	datahpupdate BANK_TARGET
	setword BATTLE_STRING_LOADER BadDreamsHurtString
	printstring 0x184
	waitmessage DELAY_1SECOND
	faintpokemon BANK_TARGET 0x0 0x0
.LReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_Harvest:
	recycleitem HarvestBSEnd
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER HarvestString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	callasm HarvestActivateBerry

HarvestBSEnd:
	setbyte FORM_COUNTER 0x0
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_CudChew:
	recycleitem HarvestBSEnd
	call BattleScript_AbilityPopUp
	call BattleScript_AbilityPopUpRevert
	callasm CudChewBerryEat
	removeitem BANK_SCRIPTING
	callasm ClearDoingPluckItemEffect
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_Pickup:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER PickupString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_BallFetch:
	call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING ANIM_SNATCH_GRAB_STAT_BOOST 0x0
	setword BATTLE_STRING_LOADER gText_BallFetchRetrievedItem
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_EmergencyExitEnd3:
	call BattleScript_EmergencyExit
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AttackerCantUseMove:
	attackstringnoprotean
	ppreduce
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER CantUseMoveString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	orword HIT_MARKER, HITMARKER_UNABLE_TO_USE_MOVE
	goto BS_MOVE_END

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_FlashFireBoost_PPLoss:
	ppreduce
BattleScript_FlashFireBoost:
	call BattleScript_AttackstringBackupScriptingBank
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUp
	callasm ApplyFlashFireBoost
	printfromtable gFlashFireStringIds
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	orbyte OUTCOME OUTCOME_NOT_AFFECTED
	goto BS_MOVE_END

.global BattleScript_AttackstringBackupScriptingBank
BattleScript_AttackstringBackupScriptingBank:
	copybyte FORM_COUNTER, BATTLE_SCRIPTING_BANK @;Backup in case of Protean
	attackstring
	copybyte BATTLE_SCRIPTING_BANK, FORM_COUNTER
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MoveHPDrain_PPLoss:
	ppreduce
BattleScript_MoveHPDrain:
	call BattleScript_AttackstringBackupScriptingBank
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUp
	playanimation BANK_TARGET ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER HITMARKER_IGNORE_SUBSTITUTE
	healthbarupdate BANK_TARGET
	datahpupdate BANK_TARGET
	printstring 0x4B @;STRINGID_PKMNREGAINEDHEALTH
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	orbyte OUTCOME OUTCOME_NOT_AFFECTED
	goto BS_MOVE_END

BattleScript_MonMadeMoveUseless_PPLoss:
	ppreduce
BattleScript_MonMadeMoveUseless:
	call BattleScript_AttackstringBackupScriptingBank
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUp
	printstring 0x1B @;STRINGID_ITDOESNTAFFECT
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	orbyte OUTCOME OUTCOME_NOT_AFFECTED
	goto BS_MOVE_END

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MoveStatDrain_PPLoss:
	ppreduce
BattleScript_MoveStatDrain:
	orbyte OUTCOME OUTCOME_NOT_AFFECTED
	call BattleScript_AttackstringBackupScriptingBank
	pause DELAY_HALFSECOND
	call BattleScript_TargetAbilityStatRaise
	goto BS_MOVE_END

BattleScript_TargetAbilityStatRaise:
	call BattleScript_AbilityPopUp
	statbuffchange BANK_TARGET BattleScript_TargetAbilityStatRaiseReturn
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_TargetAbilityStatRaiseReturn
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printstring 0xD8 @;STRINGID_PKMNSSTATCHANGED4
	waitmessage DELAY_1SECOND
	
BattleScript_TargetAbilityStatRaiseReturn:
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AbilityApplySecondaryEffect:
	waitstateatk
	copybyte FORM_COUNTER BATTLE_SCRIPTING_BANK
	call BattleScript_AbilityPopUp
	waitstateatk
	seteffectsecondary
	copybyte BATTLE_SCRIPTING_BANK FORM_COUNTER
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_RoughSkinActivates:
	call BattleScript_AbilityPopUp
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG
	healthbarupdate BANK_ATTACKER
	datahpupdate BANK_ATTACKER
	printstring 0xCF @;STRINGID_PKMNHURTSWITH
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	faintpokemon BANK_ATTACKER 0x0 0x0
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_VolatileExplosionActivates:
    call BattleScript_AbilityPopUp
    orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG | HITMARKER_GRUDGE
    healthbarupdate BANK_ATTACKER
    datahpupdate BANK_ATTACKER
    printstring 0xCF
    waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
    bicword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG | HITMARKER_GRUDGE
    faintpokemon BANK_ATTACKER 0x0 0x0
    callasm CheckTerrainAndSetVolatileExplosion
	end3

BattleScript_VolatileExplosion_SetTerrain:
    callasm TransferTerrainData
    waitstateatk
    playanimation2 BANK_SCRIPTING ANIM_ARG_1 0x0
    setword BATTLE_STRING_LOADER ElectricTerrainSetString
    printstring 0x184
    waitmessage DELAY_1SECOND
    callasm TryActivateQuarkDrive @;规则7：克充能先于种子发动
    setbyte SEED_HELPER 0
    callasm SeedRoomServiceLooper
    callasm TryActivateMimicry
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

.global DestinyKnotString
BattleScript_CuteCharmActivates:
	call BattleScript_AbilityPopUp
	status2animation BANK_ATTACKER STATUS2_INLOVE
	printstring 0x136
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	jumpifsecondarystatus BANK_TARGET STATUS2_INLOVE CuteCharmActivatesReturn
	jumpifability BANK_TARGET ABILITY_OBLIVIOUS CuteCharmActivatesReturn
	jumpifabilitypresenttargetfield ABILITY_AROMAVEIL CuteCharmActivatesReturn
	jumpifhelditemeffect BANK_ATTACKER ITEM_EFFECT_DESTINY_KNOT CuteCharmDestinyKnot

CuteCharmActivatesReturn:
	return

CuteCharmDestinyKnot:
	tryinfatuatebank BANK_TARGET CuteCharmActivatesReturn
	playanimation BANK_ATTACKER ANIM_ITEM_USE 0x0
	status2animation BANK_TARGET STATUS2_INLOVE
	copyarray BATTLE_SCRIPTING_BANK TARGET_BANK 0x1
	setword BATTLE_STRING_LOADER DestinyKnotString
	printstring 0x184
	waitmessage DELAY_1SECOND
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_WeakArmorActivates:
	jumpifstat BANK_TARGET GREATERTHAN STAT_DEF STAT_MIN WeakArmorModDef
	jumpifstat BANK_TARGET EQUALS STAT_SPD STAT_MAX WeakArmorReturn

WeakArmorModDef:
	call BattleScript_AbilityPopUp
	jumpifstat BANK_TARGET EQUALS STAT_DEF STAT_MIN WeakArmorModSpd
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE @;Ignored Sheer Force
	setstatchanger STAT_DEF | DECREASE_1
	statbuffchange BANK_TARGET | STAT_CERTAIN WeakArmorModSpd
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 WeakArmorModSpd
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	
WeakArmorModSpd:
	jumpifstat BANK_TARGET EQUALS STAT_SPD STAT_MAX WeakArmorRevertPopUp
	setstatchanger STAT_SPD | INCREASE_2
	statbuffchange BANK_TARGET | STAT_CERTAIN WeakArmorRevertPopUp
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 WeakArmorRevertPopUp
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND
	
WeakArmorRevertPopUp:
	bicword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
	call BattleScript_AbilityPopUpRevert

WeakArmorReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_CursedBodyActivates:
	disablelastusedattack BANK_ATTACKER CursedBodyReturn
	call BattleScript_AbilityPopUp
	swapattackerwithtarget @;So the right string prints
	printstring 0x84 @;STRINGID_PKMNMOVEWASDISABLED
	waitmessage DELAY_1SECOND
	swapattackerwithtarget
	call BattleScript_AbilityPopUpRevert
	
CursedBodyReturn:
	return
	
@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MummyActivates:
	call BattleScript_AbilityPopUp
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	copyarray BATTLE_SCRIPTING_BANK USER_BANK 0x1
	call BattleScript_AbilityPopUp
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	setability BANK_ATTACKER ABILITY_MUMMY
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER MummyString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_LingeringAromaActivates:
	call BattleScript_AbilityPopUp
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	copyarray BATTLE_SCRIPTING_BANK USER_BANK 0x1
	call BattleScript_AbilityPopUp
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	setability BANK_ATTACKER ABILITY_LINGERINGAROMA
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER MummyString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_WanderingSpiritActivates:
	swapattackerwithtarget
	abilityswap BattleScript_WanderingSpiritActivatesReturn
	callasm TransferAbilityPopUpHelperAsWanderingSpirit
	playanimation BANK_SCRIPTING ANIM_LOAD_ABILITY_POP_UP 0x0
	call BattleScript_AbilityPopUpRevert

	call BattleScript_AbilityPopUp
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	copyarray BATTLE_SCRIPTING_BANK TARGET_BANK 0x1
	call BattleScript_AbilityPopUp
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	printstring 0xB8
	waitmessage DELAY_1SECOND
	tryactivateswitchinability BANK_ATTACKER
	swapattackerwithtarget
	callasm RestoreOriginalAttackerAndTarget
	swapattackerwithtarget
	tryactivateswitchinability BANK_TARGET
	swapattackerwithtarget
	callasm RestoreOriginalAttackerAndTarget
	return

BattleScript_WanderingSpiritActivatesReturn:
	swapattackerwithtarget
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
	
BattleScript_GooeyActivates:
	call BattleScript_AbilityPopUp
	swapattackerwithtarget @;Allows for abilities like Defiant and Mirror Armor to have their proper effect
	setbyte STAT_ANIM_PLAYED 0x0
	playstatchangeanimation BANK_TARGET STAT_ANIM_SPD STAT_ANIM_DOWN
	setstatchanger STAT_SPD | DECREASE_1
	statbuffchange STAT_TARGET | STAT_BS_PTR GooeyReturn
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 GooeyReturn
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert

GooeyReturn:
	swapattackerwithtarget
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_NeedleGrudgeActivates:
    call BattleScript_AbilityPopUp
    setword BATTLE_STRING_LOADER gText_NeedleGrudgeCurse
    printstring 0x184
    waitmessage DELAY_1SECOND
    call BattleScript_AbilityPopUpRevert
    return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_IllusionBroken:
	callasm TransferIllusionBroken
	call BattleScript_AbilityPopUp
	reloadhealthbar BANK_TARGET
	playanimation BANK_TARGET ANIM_TRANSFORM 0x0
	setword BATTLE_STRING_LOADER IllusionWoreOffString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return
	
BattleScript_IllusionBrokenFaint:
	callasm TransferIllusionBroken
	call BattleScript_AbilityPopUp
	reloadhealthbar BANK_SCRIPTING
	callasm CycleScriptingBankHealthBetween0And1
	playanimation BANK_SCRIPTING ANIM_TRANSFORM 0x0
	callasm CycleScriptingBankHealthBetween0And1
	setword BATTLE_STRING_LOADER IllusionWoreOffString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AngerPointActivates:
	call BattleScript_AbilityPopUp
	setstatchanger STAT_ATK | INCREASE_1
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	setword BATTLE_STRING_LOADER AngerPointString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_SynchronizeActivates:
	pause 0x10
	call BattleScript_AbilityPopUp
	jumpifstatus BANK_TARGET STATUS_ANY SynchronizeNoEffect
	jumpifsideaffecting BANK_TARGET SIDE_SAFEGUARD SynchronizeSafeguard
	seteffectprimary
	jumpifstatus BANK_TARGET STATUS_ANY SynchronizeReturn

SynchronizeNoEffect:
	setword BATTLE_STRING_LOADER SynchronizeNoEffectString
	printstring 0x184
	waitmessage DELAY_1SECOND
	goto SynchronizeReturn
	
SynchronizeSafeguard:
	printstring 0x50
	waitmessage DELAY_1SECOND

SynchronizeReturn:
	call BattleScript_AbilityPopUpRevert
	callasm RestoreBanksFromSynchronize
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AbilityChangedType: @;For Protean
	pause DELAY_HALFSECOND
	callasm DoProteanTypeChange
	call BattleScript_AbilityPopUp
	printstring 0x49 @;STRINGID_PKMNCHANGEDTYPE - uses ATTACKER
	waitmessage DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	return
	
BattleScript_AbilityChangedTypeContact:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_AbilityChangedType
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_DisguiseTookDamage:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER MimikyuDisguisedTookDamageString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return
	
@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_DisguiseTransform:
	playanimation BANK_TARGET ANIM_TRANSFORM 0x0
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG
	graphicalhpupdate BANK_SCRIPTING
	datahpupdate BANK_SCRIPTING
	bicword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG
	setword BATTLE_STRING_LOADER DisguiseBustedString
	printstring 0x184
	waitmessage DELAY_1SECOND
	return
	
@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_IceFaceTookDamage:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_IceFaceTookDamage
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_IceFaceTransform:
	playanimation BANK_TARGET ANIM_TRANSFORM 0x0
	setword BATTLE_STRING_LOADER gText_IceFaceBusted
	printstring 0x184
	waitmessage DELAY_1SECOND
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_EnduredSturdy:
	pause 0x10
	call BattleScript_AbilityPopUp
	printstring 0x99 @;STRINGID_PKMNENDUREDHIT
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_Receiver:
	playanimation BANK_SCRIPTING ANIM_LOAD_ABILITY_POP_UP 0x0
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER ReceiverString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	clearspecialstatusbit BANK_SCRIPTING STATUS3_SWITCH_IN_ABILITY_DONE
	tryactivateswitchinability BANK_SCRIPTING
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_Symbiosis:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_SymbiosisTransfer
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_ValiantActivates:
	call BattleScript_AbilityPopUp
	setstatchanger STAT_ATK | INCREASE_1
	statbuffchange STAT_ATTACKER | STAT_CERTAIN ValiantSpAtk
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 ValiantSpAtk
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

ValiantSpAtk:
	setstatchanger STAT_SPATK | INCREASE_1
	statbuffchange STAT_ATTACKER | STAT_CERTAIN ValiantSpd
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 ValiantSpd
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

ValiantSpd:
	setstatchanger STAT_SPD | INCREASE_1
	statbuffchange STAT_ATTACKER | STAT_CERTAIN ValiantEnd
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 ValiantEnd
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

ValiantEnd:
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_DefiantCompetitive:
	statbuffchange STAT_TARGET | STAT_BS_PTR DefiantReturn

BattleScript_DefiantCompetitiveCall:
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 DefiantReturn
	pause DELAY_HALFSECOND
	setbyte STAT_ANIM_PLAYED 0x0
	callasm TryRemoveIntimidateAbilityPopUp
	callasm TryHideActiveAbilityPopUps @;Basically Mirror Armor
	copybyte BATTLE_SCRIPTING_BANK TARGET_BANK
	call BattleScript_AbilityPopUp
	setgraphicalstatchangevalues
	playanimation BANK_SCRIPTING ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert

DefiantReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

@;Opportunist: copied a stat increase from an opposing Pokémon. gBattleScripting.bank is
@;the Opportunist mon and gBattleScripting.statChanger holds the copied stat and stages.
BattleScript_OpportunistActivates:
	call BattleScript_AbilityPopUp
	setgraphicalstatchangevalues
	playanimation BANK_SCRIPTING ANIM_STAT_BUFF ANIM_ARG_1
	setword BATTLE_STRING_LOADER gText_RaidBattleStatBoost
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_SoulHeart:
	call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING ANIM_STAT_BUFF ANIM_ARG_1
	setword BATTLE_STRING_LOADER AbilityRaisedStatString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AbilityNoStatLoss:
	pause 0x10
	callasm TryRemoveIntimidateAbilityPopUp
	callasm TryHideActiveAbilityPopUps @;Basically Mirror Armor
	copybyte BATTLE_SCRIPTING_BANK BATTLE_COMMUNICATION
	call BattleScript_AbilityPopUp
	printstring 0xCE
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	setbyte MULTISTRING_CHOOSER 0x4
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_PartnerAbilityNoStatLoss:
	pause 0x10
	callasm TryRemoveIntimidateAbilityPopUp
	callasm TryHideActiveAbilityPopUps @;Basically Mirror Armor
	copybyte BATTLE_SCRIPTING_BANK BATTLE_COMMUNICATION
	callasm SetBattleScriptingBankForPartnerAbilityNoStatLoss
	call BattleScript_AbilityPopUp
	copybyte BATTLE_SCRIPTING_BANK BATTLE_COMMUNICATION
	printstring 0xCE
	waitmessage DELAY_1SECOND
	callasm SetBattleScriptingBankForPartnerAbilityNoStatLoss
	call BattleScript_AbilityPopUpRevert
	copybyte BATTLE_SCRIPTING_BANK BATTLE_COMMUNICATION
	setbyte MULTISTRING_CHOOSER 0x4
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AbilityNoSpecificStatLoss:
	pause 0x10
	copybyte FORM_COUNTER BATTLE_SCRIPTING_BANK
	callasm TryRemoveIntimidateAbilityPopUp
	callasm TryHideActiveAbilityPopUps @;Basically Mirror Armor
	copybyte BATTLE_SCRIPTING_BANK FORM_COUNTER
	call BattleScript_AbilityPopUp
	
BattleScript_AbilityNoSpecificStatLossPrintMessage:
	printstring 0x135
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	setbyte MULTISTRING_CHOOSER 0x3
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

.global BattleScript_MirrorArmorReflectsStatLoss
BattleScript_MirrorArmorReflectsStatLoss:
	copybyte FORM_COUNTER BATTLE_SCRIPTING_BANK
	callasm TryHideActiveAbilityPopUps @;Basically hide Gooey
	copybyte BATTLE_SCRIPTING_BANK FORM_COUNTER
	call BattleScript_AbilityPopUp
	jumpifbehindsubstitute BANK_ATTACKER BattleScript_AbilityNoSpecificStatLossPrintMessage

BattleScript_MirrorArmorReflectsStatLoss_StatChange:
	statbuffchange STAT_ATTACKER | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR BattleScript_MirrorArmorReflectsStatLossReturn
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_MirrorArmorReflectsStatLossAttackerStatCantGoLower
	setgraphicalstatchangevalues
	playanimation BANK_ATTACKER ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND

BattleScript_MirrorArmorReflectsStatLossReturn:
	call BattleScript_AbilityPopUpRevert
	return

BattleScript_MirrorArmorReflectsStatLossAttackerStatCantGoLower:
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	setbyte MULTISTRING_CHOOSER 0x3
	goto BattleScript_MirrorArmorReflectsStatLossReturn

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

.global BattleScript_MirrorArmorStickyWeb
BattleScript_MirrorArmorStickyWeb:
	copybyte BATTLE_SCRIPTING_BANK TARGET_BANK
	call BattleScript_AbilityPopUp
	callasm ChooseTargetForMirrorArmorStickyWeb
	jumpifarrayequal TARGET_BANK USER_BANK 1 BattleScript_AbilityNoSpecificStatLossPrintMessage @;No target on other side of field
	setstatchanger STAT_SPD | DECREASE_1
	goto BattleScript_MirrorArmorReflectsStatLoss_StatChange

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MirrorArmorReflectsIntimidate:
	pause 0x10
	copybyte FORM_COUNTER BATTLE_SCRIPTING_BANK
	callasm TryRemoveIntimidateAbilityPopUp
	copybyte BATTLE_SCRIPTING_BANK FORM_COUNTER
	call BattleScript_AbilityPopUp
	copybyte USER_BANK BATTLE_SCRIPTING_BANK
	callasm LoadIntimidateBankIntoTarget
	swapattackerwithtarget
	bicword HIT_MARKER HITMARKER_SWAP_ATTACKER_TARGET
	jumpifbehindsubstitute BANK_ATTACKER BattleScript_AbilityNoSpecificStatLossPrintMessage
	swapattackerwithtarget
	bicword HIT_MARKER HITMARKER_SWAP_ATTACKER_TARGET
	statbuffchange STAT_TARGET | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR BattleScript_MirrorArmorReflectsIntimidateReturn
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_MirrorArmorAttackerStatCantGoLower
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	jumpifhelditemeffect BANK_TARGET ITEM_EFFECT_ADRENALINE_ORB BattleScript_MirrorArmorAdrenalineOrb

BattleScript_MirrorArmorReflectsIntimidateReturn:
	swapattackerwithtarget @;Places the initial target in the target bank
	bicword HIT_MARKER HITMARKER_SWAP_ATTACKER_TARGET
	copybyte BATTLE_SCRIPTING_BANK FORM_COUNTER
	call BattleScript_AbilityPopUpRevert
	return
	
BattleScript_MirrorArmorAdrenalineOrb:
	call BattleScript_AdrenalineOrbCall
	goto BattleScript_MirrorArmorReflectsIntimidateReturn

BattleScript_MirrorArmorAttackerStatCantGoLower:
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	setbyte MULTISTRING_CHOOSER 0x3
	goto BattleScript_MirrorArmorReflectsIntimidateReturn

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_CastformChange:
	call BattleScript_CastformChangeRet
	end3

@;Same as above but for BattleScriptExecute contexts (end turn / battle start).
BattleScript_OpportunistActivatesEnd2:
	call BattleScript_AbilityPopUp
	setgraphicalstatchangevalues
	playanimation BANK_SCRIPTING ANIM_STAT_BUFF ANIM_ARG_1
	setword BATTLE_STRING_LOADER gText_RaidBattleStatBoost
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end2

BattleScript_CastformChangeRet:
	jumpifability BANK_SCRIPTING ABILITY_FORECAST DoCastformTransform
	goto CastformChangeSkipAbilityPopUp @;Reverting back b/c no longer has ability
	
DoCastformTransform:
	call BattleScript_AbilityPopUp
	
CastformChangeSkipAbilityPopUp:
	castformtransform
	waitstateatk
	printstring 0x13A @;STRINGID_PKMNTRANSFORMED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_TrickRoomEntryActivates:
    call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING B_ANIM_TRICK_ROOM 0x0
    setword BATTLE_STRING_LOADER TrickRoomSetAString
    printstring 0x184
    waitmessage DELAY_1SECOND
    call BattleScript_AbilityPopUpRevert
    end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_CottonDownActivates:
	call BattleScript_AbilityPopUp
	setbyte TARGET_BANK 0x0

BS_CottonDownActivatesLoop:
	setstatchanger STAT_SPD | DECREASE_1
	trygetcottondowntarget BattleScript_CottonDownActivatesReturn
	statbuffchange STAT_TARGET | STAT_NOT_PROTECT_AFFECTED | STAT_BS_PTR CottonDownActivatesLoopIncrement
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_CottonDownPrevented
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND
	goto CottonDownActivatesLoopIncrement

BattleScript_CottonDownPrevented:
	pause DELAY_HALFSECOND
	printfromtable gStatDownStringIds
	waitmessage DELAY_1SECOND

CottonDownActivatesLoopIncrement:
	jumpifword NOTANDS BATTLE_TYPE BATTLE_DOUBLE BattleScript_CottonDownActivatesReturn
	addbyte TARGET_BANK 0x1
	trygetcottondowntarget BattleScript_CottonDownActivatesReturn
	callasm TryReactiveIntimidatePopUp
	goto BS_CottonDownActivatesLoop

BattleScript_CottonDownActivatesReturn:
	callasm TryRemoveIntimidateAbilityPopUp @;In case the battle scripting bank is changed
	callasm RemoveIntimidateActive
	callasm RemoveCottonDownActive
	callasm RestoreOriginalAttackerAndTarget
	callasm RestoreOriginalTargetResultFlags
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_PerishBody:
	callasm ActivatePerishBody
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_PerishBodyActivated
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	jumpiffainted BANK_ATTACKER BattleScript_PerishBodyReturn

.global BattleScript_PerishBodyReturn
BattleScript_PerishBodyReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_SturdyPreventsOHKO:
	orword OUTCOME, OUTCOME_NOT_AFFECTED
	attackstring
	ppreduce
	pause 0x10
	copybyte BATTLE_SCRIPTING_BANK, TARGET_BANK
	call BattleScript_AbilityPopUp
	printstring 0x1B @;STRINGID_ITDOESNTAFFECT
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	goto BS_MOVE_END

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_StickyHoldActivates:
	pause 0x10
	call BattleScript_AbilityPopUp
	printstring 0x1B @;STRINGID_ITDOESNTAFFECT
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	goto BS_MOVE_END

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_DampStopsExplosion:
	attackstringnoprotean
	ppreduce
	pause DELAY_HALFSECOND
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER CantUseMoveString
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	goto BS_MOVE_END
	
@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_TookAttack:
	call BattleScript_AttackstringBackupScriptingBank
	pause 0x10
	call BattleScript_AbilityPopUp
	printstring 0x14E @;STRINGID_PKMNSXTOOKATTACK
	waitmessage DELAY_HALFSECOND
	call BattleScript_AbilityPopUpRevert
	orword HIT_MARKER HITMARKER_ATTACKSTRING_PRINTED
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AvoidedMoveWithAbility:
	call BattleScript_AbilityPopUp
	printstring 0x1B @;STRINGID_ITDOESNTAFFECT
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MimicryTransformed:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_AbilityChangedType
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

BattleScript_MimicryReturnedToNormal:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_MimicryReturnedToNormal
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_CramorantCatchPrey:
	call BattleScript_AbilityPopUp
	playanimation BANK_ATTACKER ANIM_TRANSFORM 0x0
	call BattleScript_AbilityPopUpRevert
	return

BattleScript_CramorantSpitPrey:
	call BattleScript_AbilityPopUp
	jumpiffainted BANK_TARGET BattleScript_CramorantSpitPrey_Fainted
	playanimation BANK_TARGET ANIM_TRANSFORM 0x0
BattleScript_CramorantSpitPrey_PostTransform:
	call BattleScript_AbilityPopUpRevert
	jumpifability BANK_ATTACKER ABILITY_MAGICGUARD BattleScript_CramorantSpitPrey_SetEffect
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG
	healthbarupdate BANK_ATTACKER
	datahpupdate BANK_ATTACKER
	printstring 0xCF @;STRINGID_PKMNHURTSWITH
	waitmessage DELAY_1SECOND
	faintpokemon BANK_ATTACKER 0x0 0x0
	jumpiffainted BANK_ATTACKER BattleScript_CramorantSpitPrey_Return

BattleScript_CramorantSpitPrey_SetEffect:
	swapattackerwithtarget
	seteffectprimary
	swapattackerwithtarget
BattleScript_CramorantSpitPrey_Return:
	return

BattleScript_CramorantSpitPrey_Fainted:
	callasm CycleScriptingBankHealthBetween0And1
	playanimation BANK_TARGET ANIM_TRANSFORM 0x0
	callasm CycleScriptingBankHealthBetween0And1
	goto BattleScript_CramorantSpitPrey_PostTransform

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_AbilityPopUp:
	callasm TransferAbilityPopUpHelper
	recordlastability BANK_SCRIPTING
	playanimation BANK_SCRIPTING ANIM_LOAD_ABILITY_POP_UP 0x0
	return

BattleScript_AbilityPopUpRevert:
	playanimation BANK_SCRIPTING ANIM_REMOVE_ABILITY_POP_UP 0x0
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_AngerShellActivates:
	jumpifstat BANK_TARGET GREATERTHAN STAT_DEF STAT_MIN AngerShellModDef
	jumpifstat BANK_TARGET GREATERTHAN STAT_SPDEF STAT_MIN AngerShellModDef
	@;双防都已到最低：只弹窗并进入提升段（原先误判速度满级就整体中止）
	call BattleScript_AbilityPopUp
	goto AngerShellModSpd

AngerShellModDef:
	call BattleScript_AbilityPopUp
	setbyte STAT_ANIM_PLAYED 0x0
	playstatchangeanimation BANK_TARGET, STAT_ANIM_DEF | STAT_ANIM_SPDEF, STAT_ANIM_DOWN | STAT_ANIM_IGNORE_ABILITIES
AS_SkipTo:
	setstatchanger STAT_DEF | DECREASE_1
	statbuffchange BANK_TARGET | STAT_BS_PTR | STAT_CERTAIN AS_LowerSpDef
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 AS_LowerSpDef
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

AS_LowerSpDef:
	setstatchanger STAT_SPDEF | DECREASE_1
	statbuffchange BANK_TARGET | STAT_BS_PTR | STAT_CERTAIN AngerShellModSpd
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 AngerShellModSpd
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND
	
AngerShellModSpd:
	jumpifstat BANK_TARGET EQUALS STAT_SPD STAT_MAX AngerShellModSpAtk
	setstatchanger STAT_SPD | INCREASE_1
	statbuffchange BANK_TARGET | STAT_CERTAIN AngerShellModSpAtk
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 AngerShellModSpAtk
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

AngerShellModSpAtk:
	jumpifstat BANK_TARGET EQUALS STAT_SPATK STAT_MAX AngerShellModAtk
	setstatchanger STAT_SPATK | INCREASE_1
	statbuffchange BANK_TARGET | STAT_CERTAIN AngerShellModAtk
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 AngerShellModAtk
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

AngerShellModAtk:
	jumpifstat BANK_TARGET EQUALS STAT_ATK STAT_MAX AngerShellRevertPopUp
	setstatchanger STAT_ATK | INCREASE_1
	statbuffchange BANK_TARGET | STAT_CERTAIN AngerShellRevertPopUp
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 AngerShellRevertPopUp
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND
	
AngerShellRevertPopUp:
	bicword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
	call BattleScript_AbilityPopUpRevert

AngerShellReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_ElectromorphosisActivates:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_ElectromorphosisActivates
	printstring 0x184
	playanimation BANK_SCRIPTING ANIM_CHARGE2 0x0
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_FallingCoconutActivates:
	call BattleScript_RoughSkinActivates
	jumpiffainted BANK_ATTACKER FallingCoconutReturn

	@; 降低攻击者 1 级防御
	swapattackerwithtarget @;让 target 指向攻击者，便于复用降能力脚本
	statbuffchange BANK_TARGET BattleScript_TargetAbilityStatRaiseReturn
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BattleScript_TargetAbilityStatRaiseReturn
	setgraphicalstatchangevalues
	playanimation BANK_TARGET ANIM_STAT_BUFF ANIM_ARG_1
	printstring 0xD8 @;STRINGID_PKMNSSTATCHANGED4
	waitmessage DELAY_1SECOND
	swapattackerwithtarget

FallingCoconutReturn:
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_ElectromorphosisActivatess:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_ElectromorphosisActivatess
	printstring 0x184
	playanimation BANK_SCRIPTING ANIM_CHARGE2 0x0
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_HighVoltageCharge:
	call BattleScript_AbilityPopUp
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	playanimation BANK_SCRIPTING ANIM_CHARGE2 0x0
	setword BATTLE_STRING_LOADER gText_HighVoltageCharge
	printstring 0x184
	waitmessage DELAY_1SECOND
	end2

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_NirvanaRevive:
	call BattleScript_AbilityPopUp
	playanimation BANK_TARGET ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_TARGET
	datahpupdate BANK_TARGET
	printstring 0x4B
	waitmessage DELAY_1SECOND
	printfromtable gWeatherAbilityStrings
	waitstateatk
	playanimation2 BANK_SCRIPTING ANIM_ARG_1 0x0
	setword BATTLE_STRING_LOADER gText_NirvanaRevive
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	call 0x81D92DC @;BattleScript_WeatherFormChanges
	return

BattleScript_NirvanaReviveNoWeather:
	call BattleScript_AbilityPopUp
	playanimation BANK_TARGET ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_TARGET
	datahpupdate BANK_TARGET
	printstring 0x4B
	waitmessage DELAY_1SECOND
	setword BATTLE_STRING_LOADER gText_NirvanaRevive
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	return

BattleScript_RevivalActivates:
	call BattleScript_AbilityPopUp
	printfromtable gWeatherAbilityStrings
	waitstateatk
	playanimation2 BANK_SCRIPTING ANIM_ARG_1 0x0
	playanimation BANK_ATTACKER ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_ATTACKER
	datahpupdate BANK_ATTACKER
	printstring 0x4B
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	call 0x81D92DC @;BattleScript_WeatherFormChanges
	end3

BattleScript_RevivalHealActivates:
	call BattleScript_AbilityPopUp
	playanimation BANK_ATTACKER ANIM_HEALING_SPARKLES 0x0
	orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE
	graphicalhpupdate BANK_ATTACKER
	datahpupdate BANK_ATTACKER
	printstring 0x4B
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

BattleScript_IceCrystalPurgeActivates:
    call BattleScript_AbilityPopUp
    setword BATTLE_STRING_LOADER gText_IceCrystalPurge
    printstring 0x184
    waitmessage DELAY_1SECOND
    call BattleScript_AbilityPopUpRevert
    end3

@;atk52_switchineffects 内部使用：以 return 结尾，弹回 switchineffects 继续状态机
BattleScript_IceCrystalPurgeActivatesRet:
    call BattleScript_AbilityPopUp
    setword BATTLE_STRING_LOADER gText_IceCrystalPurge
    printstring 0x184
    waitmessage DELAY_1SECOND
    call BattleScript_AbilityPopUpRevert
    return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_TeaPartyActivates:
	call BattleScript_AbilityPopUp
	setword BATTLE_STRING_LOADER gText_TeaPartyActivate
	printstring 0x184
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	setbyte gBattleCommunication + 0, 0        @ 重置循环下标
TeaParty_Loop:
	callasm TeaPartyPickNextTarget
	jumpifbyte EQUALS gBattleCommunication + 0, 0xFF, TeaParty_End
	callasm TeaPartyLoadStatusEffect
	seteffectprimary
	goto TeaParty_Loop
TeaParty_End:
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_QuarkDriveActivates:
	call BattleScript_AbilityPopUp
	printstring STRINGID_ELECTRICTERRAINACTIVATEDABILITY
	waitmessage DELAY_1SECOND
	printstring STRINGID_STATWASHEIGHTENED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_QuarkDriveActivates2:
	call BattleScript_AbilityPopUp
	printstring STRINGID_ELECTRICTERRAINACTIVATEDABILITY
	waitmessage DELAY_1SECOND
	printstring STRINGID_STATWASHEIGHTENED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	goto BS_MOVE_END

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_ProtosynthesisActivates:
	call BattleScript_AbilityPopUp
	printstring STRINGID_SUNLIGHTACTIVATEDABILITY
	waitmessage DELAY_1SECOND
	printstring STRINGID_STATWASHEIGHTENED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_ProtosynthesisActivates2:
	call BattleScript_AbilityPopUp
	printstring STRINGID_SUNLIGHTACTIVATEDABILITY
	waitmessage DELAY_1SECOND
	printstring STRINGID_STATWASHEIGHTENED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	goto BS_MOVE_END

BattleScript_BoosterEnergyActivates:
	call BattleScript_AbilityPopUp
	printstring STRINGID_STATWASHEIGHTENED
	waitmessage DELAY_1SECOND
	call BattleScript_AbilityPopUpRevert
	removeitem BANK_SCRIPTING
	end3

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_PhantomWallShattered:
	call BattleScript_AbilityPopUp
	playanimation BANK_SCRIPTING ANIM_SUBSTITUTE_REMOVAL 0x0
	waitanimation
    setword BATTLE_STRING_LOADER gText_PhantomWallShattered
    printstring 0x184
    waitmessage DELAY_1SECOND
    call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_SpikeClawActivates:
    call BattleScript_AbilityPopUp
    orword HIT_MARKER, HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_NON_ATTACK_DMG | HITMARKER_GRUDGE
	playanimation BANK_SCRIPTING ANIM_HEALING_SPARKLES 0x0
    waitanimation
    graphicalhpupdate BANK_SCRIPTING
    datahpupdate BANK_SCRIPTING
    setword BATTLE_STRING_LOADER gText_SpikeClawHeal
    printstring 0x184
    waitmessage DELAY_1SECOND
	jumpifstat BANK_SCRIPTING EQUALS STAT_ATK STAT_MAX SpikeClaw_AttackBoostEnd
    setbyte STAT_ANIM_PLAYED 0x0
    playstatchangeanimation BANK_SCRIPTING, STAT_ANIM_ATK, STAT_ANIM_UP | STAT_ANIM_IGNORE_ABILITIES
	setstatchanger STAT_ATK | INCREASE_1
    statbuffchange BANK_SCRIPTING | STAT_BS_PTR | STAT_CERTAIN SpikeClaw_AttackBoostEnd
    jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 SpikeClaw_AttackBoostEnd
    printfromtable gStatUpStringIds
    waitmessage DELAY_1SECOND

SpikeClaw_AttackBoostEnd:
	call BattleScript_AbilityPopUpRevert
    return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_BrokenClawSubstitute:
	call BattleScript_AbilityPopUp
	jumpifstat BANK_TARGET EQUALS STAT_DEF STAT_MIN BrokenClaw_CheckSubstitute
	setbyte STAT_ANIM_PLAYED 0x0
	playstatchangeanimation BANK_TARGET, STAT_ANIM_DEF, STAT_ANIM_DOWN | STAT_ANIM_IGNORE_ABILITIES
	setstatchanger STAT_DEF | DECREASE_1
	statbuffchange BANK_TARGET | STAT_BS_PTR | STAT_CERTAIN BrokenClaw_End
	jumpifbyte EQUALS MULTISTRING_CHOOSER 0x2 BrokenClaw_End
	printfromtable gStatUpStringIds
	waitmessage DELAY_1SECOND

BrokenClaw_CheckSubstitute:
	jumpifbehindsubstitute BANK_TARGET BrokenClaw_End
    waitstateatk
    playanimation BANK_TARGET ANIM_SUBSTITUTE2 0x0
    waitanimation
	callasm SetBrokenClawSubstitute +1
    setword BATTLE_STRING_LOADER gText_BrokenClawMadeSubstitute
    printstring 0x184
    waitmessage DELAY_1SECOND
    
BrokenClaw_End:
	call BattleScript_AbilityPopUpRevert
    return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_SetPuppetConfusion:
	call BattleScript_AbilityPopUp
	pause 0x10
	call BattleScript_AbilityPopUpRevert
	goto BattleScript_MoveEffectConfusion

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

BattleScript_MoveEffectConfusion:
	chosenstatus2animation 0x2, STATUS2_CONFUSION
	printstring 67
	waitmessage DELAY_1SECOND
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
BattleScript_ToxicDebrisActivates:
	call BattleScript_AbilityPopUp
	playanimation BANK_ATTACKER ANIM_TOXICSPIKES2 0x0
	waitmessage DELAY_1SECOND
	setword BATTLE_STRING_LOADER ToxicSpikesLayString
	printstring 0x184
	call BattleScript_AbilityPopUpRevert
	return

@;@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

.global HarvestString
AdrenalineOrbString: .byte 0xFD, 0x10, 0x03, 0x0B, 0x02, 0xE6, 0x0A, 0xEC, 0x0B, 0x14, 0xFE, 0x0C, 0xE2, 0x04, 0x49, 0x08, 0x9E, 0x0C, 0x9F, 0x03, 0x0B, 0x0C, 0x7C, 0x03, 0x6D, 0x3C, 0xFF
HurtByAbilityString: .byte 0xFD, 0x10, 0x0C, 0x21, 0x0B, 0xA9, 0x08, 0x9E, 0x3C, 0xFF
BadDreamsHurtString: .byte 0xFD, 0x10, 0x0D, 0xA4, 0x08, 0x62, 0x0B, 0x21, 0x09, 0xCC, 0x08, 0x9E, 0x3C, 0xFF
HarvestString: .byte 0xFD, 0x13, 0x0C, 0x1A, 0x05, 0x7E, 0x08, 0x9E, 0xFE, 0x0F, 0x0B, 0x04, 0x60, 0xFD, 0x16, 0x3C, 0xFF
PickupString: .byte 0xFD, 0x13, 0x10, 0x45, 0x03, 0x04, 0x08, 0x9E, 0xFE, 0x0F, 0x0B, 0x04, 0x60, 0xFD, 0x16, 0x3C, 0xFF
DestinyKnotString: .byte 0xFD, 0x13, 0x01, 0x78, 0xFE, 0xFD, 0x16, 0x09, 0x6C, 0x10, 0xD0, 0x08, 0x9E, 0x3C, 0xFF
MummyString: .byte 0xFD, 0x0F, 0x03, 0x0B, 0x0C, 0xD9, 0x0E, 0x5F, 0xFE, 0x01, 0xA1, 0x02, 0x4B, 0x08, 0x9E, 0xFD, 0x19, 0x3C, 0xFF
AngerPointString: .byte 0xFD, 0x10, 0x03, 0x0B, 0xFD, 0x19, 0xFE, 0x05, 0xF4, 0x0A, 0x9F, 0xFD, 0x00, 0x0C, 0xE2, 0x0B, 0xDB, 0x03, 0x04, 0x08, 0x9E, 0x11, 0x26, 0x04, 0x49, 0x3C, 0xFF
IllusionWoreOffString: .byte 0xFD, 0x13, 0x03, 0x0B, 0x05, 0x50, 0x07, 0xA5, 0xFE, 0x0E, 0x28, 0x0B, 0xE3, 0x08, 0x9E, 0x3C, 0xFF
SynchronizeNoEffectString: .byte 0x10, 0x55, 0x03, 0x79, 0xFD, 0x10, 0xFE, 0x09, 0x53, 0x0F, 0x7E, 0x0E, 0x32, 0x04, 0xC3, 0xB0, 0xB0, 0xFF

MimikyuDisguisedTookDamageString: .byte 0xFD, 0x10, 0x03, 0x0B, 0x05, 0x3A, 0x0A, 0x5F, 0xFE, 0x0C, 0xE7, 0x0C, 0x9F, 0x02, 0x52, 0x0C, 0x21, 0x08, 0x9E, 0x04, 0x6D, 0x05, 0x84, 0x3C, 0xFF
DisguiseBustedString: .byte 0xFD, 0x10, 0x03, 0x0B, 0xFE, 0x05, 0x3A, 0x0A, 0x5F, 0x0D, 0x39, 0x09, 0x1E, 0x08, 0x9E, 0x3C, 0xFF
ReceiverString: .byte 0xFD, 0x13, 0x05, 0xB7, 0x02, 0x52, 0x08, 0x9E, 0xFE, 0xFD, 0x11, 0x03, 0x0B, 0xFD, 0x1B, 0x3C, 0xFF
DefiantString: .byte 0xFD, 0x13, 0x03, 0x0B, 0xFD, 0x1A, 0xFE, 0x02, 0xD3, 0x04, 0x05, 0x0C, 0xE2, 0x0B, 0xDB, 0x08, 0x9E, 0x0C, 0x9F, 0x03, 0x0B, 0xFD, 0x00, 0x3C, 0xFF
