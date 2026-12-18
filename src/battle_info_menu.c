#include "../include/global.h"
#include "defines.h"
#include "defines_battle.h"
#include "../include/bg.h"
#include "../include/battle.h"
#include "../include/event_data.h"
#include "../include/gpu_regs.h"
#include "../include/item.h"
#include "../include/list_menu.h"
#include "../include/main.h"
#include "../include/malloc.h"
#include "../include/menu.h"
#include "../include/palette.h"
#include "../include/pokemon.h"
#include "../include/pokemon_icon.h"
#include "../include/reshow_battle_screen.h"
#include "../include/scanline_effect.h"
#include "../include/sound.h"
#include "../include/sprite.h"
#include "../include/string_util.h"
#include "../include/task.h"
#include "../include/text.h"
#include "../include/text_window.h"
#include "../include/window.h"
#include "../include/constants/abilities.h"
#include "../include/constants/battle.h"
#include "../include/constants/moves.h"
#include "../include/constants/songs.h"

#include "../include/new/battle_info_menu.h"
#include "../include/new/debug_battle_menu_text.h"
#include "../include/new/item.h"
#include "../include/new/move_menu.h"
#include "../include/new/ram_locs.h"
#include "../include/new/ram_locs_battle.h"
#include "../include/new/Vanilla_functions.h"
#include "../include/new/Vanilla_functions_battle.h"

#ifdef BATTLE_INFO_MENU

extern const u8 gStatStageRatios[][2];  //battle_start_turn_start.c: 能力等级倍率表 {分子, 分母}

/*
battle_info_menu.c
	战斗中的只读对战信息屏 (L 键打开, 参考 debug_battle_menu.c 的界面骨架):
	 - 左上: 当前查看的宝可梦 (L/R 切换) + 按键提示
	 - 左下: 场上效果列表 (天气/场地/空间/重力/我方与对手的墙壁和陷阱), 上下移动选中
	 - 右上: 选中效果的剩余回合 (永久效果显示「永久」)
	 - 右下: 当前宝可梦的七项能力等级
	   等级用 6 格仪表表示: 0 级 = 6 个圆点, 升/降各显示对应数量的上下箭头
	只读展示, 不修改任何战斗数据; 退出后回到行动选择。
*/

#define BI_BG				0
#define BI_MAX_FIELDS		40
#define BI_LABEL_LEN		28
#define BI_FONT				2
#define BI_FONT_SMALL		0
#define BI_NO_TASK			0xFF
#define BI_PERM				0xFF	//没有回合数的效果(陷阱类)
#define BI_EMPTY			0xFE	//列表占位符(场上没有效果)

#define BI_FRAME_TILE		410
#define BI_FRAME_PAL		15

#define BI_HEADER_ICON_X	26
#define BI_HEADER_ICON_Y	24

//能力等级仪表: 6 格, 每格 5px 宽 + 2px 间隔
#define BI_GAUGE_SLOTS		6
#define BI_GAUGE_PITCH		7
#define BI_GAUGE_X			44

enum
{
	WIN_HEADER,
	WIN_FIELD,
	WIN_STATS,
	WIN_INFO,
};

enum
{
	FX_WEATHER,
	FX_TERRAIN,
	FX_TRICKROOM,
	FX_MAGICROOM,
	FX_WONDERROOM,
	FX_GRAVITY,
	FX_TAILWIND,
	FX_REFLECT,
	FX_LIGHTSCREEN,
	FX_SAFEGUARD,
	FX_MIST,
	FX_STEALTHROCK,
	FX_SPIKES,
	FX_TSPIKES,
	FX_STICKYWEB,
	FX_STEELSURGE,
	FX_PSYCHICSUPP,
	FX_COUNT,
};

struct BIMenu
{
	u8 battler;
	u8 listTaskId;
	u8 fieldCount;
	u8 cursor;
	u8 headerIcon;
	u8 turns[BI_MAX_FIELDS];
	u8 labels[BI_MAX_FIELDS][BI_LABEL_LEN];
	struct ListMenuItem items[BI_MAX_FIELDS];
	u8 header[40];
};

#define tStateLo data[0]
#define tStateHi data[1]

void TransferPlttBuffer(void);

static void CB2_BattleInfoMenu(void);
static void Task_BIFadeIn(u8 taskId);
static void Task_BIInput(u8 taskId);
static void Task_BIFadeOut(u8 taskId);
static void Controller_BIFadeOut(void);
static void Controller_BIWaitForInfo(void);
static void BI_DrawHeader(struct BIMenu* d);
static void BI_DrawStats(struct BIMenu* d);
static void BI_DrawTurns(struct BIMenu* d);
static void BI_RebuildFieldList(struct BIMenu* d);

//天气: 原始天气优先于普通天气判定
static const u8 sWxHarshSun[] = CN("大日照");
static const u8 sWxHeavyRain[] = CN("大雨");
static const u8 sWxTurbulence[] = CN("乱流");
static const u8 sWxSun[] = CN("大晴天");
static const u8 sWxRain[] = CN("下雨");
static const u8 sWxSandstorm[] = CN("沙暴");
static const u8 sWxSnow[] = CN("下雪");
static const u8 sWxFog[] = CN("起雾");

static const u8 sTrElectric[] = CN("电气场地");
static const u8 sTrGrassy[] = CN("青草场地");
static const u8 sTrMisty[] = CN("薄雾场地");
static const u8 sTrPsychic[] = CN("精神场地");

static const u8* const sTerrainNames[] =
{
	[ELECTRIC_TERRAIN] = sTrElectric,
	[GRASSY_TERRAIN] = sTrGrassy,
	[MISTY_TERRAIN] = sTrMisty,
	[PSYCHIC_TERRAIN] = sTrPsychic,
};

static const u8 sLblPerm[] = CN("永久");

static const u8 sLblAtk[] = CN("攻击");
static const u8 sLblDef[] = CN("防御");
static const u8 sLblSpe[] = CN("速度");
static const u8 sLblSpA[] = CN("特攻");
static const u8 sLblSpD[] = CN("特防");
static const u8 sLblAcc[] = CN("命中");
static const u8 sLblEva[] = CN("闪避");

static const u8* const sStageLabels[7] =
{
	sLblAtk, sLblDef, sLblSpe, sLblSpA, sLblSpD, sLblAcc, sLblEva,
};

static const u8 sLblTrickRoom[] = CN("戏法空间");
static const u8 sLblMagicRoom[] = CN("魔法空间");
static const u8 sLblWonderRoom[] = CN("奇妙空间");
static const u8 sLblGravity[] = CN("重力");
static const u8 sLblAlly[] = CN("我方");
static const u8 sLblFoe[] = CN("对手");
static const u8 sLblTailwind[] = CN("顺风");
static const u8 sLblReflect[] = CN("反射壁");
static const u8 sLblLightScreen[] = CN("光墙");
static const u8 sLblSafeguard[] = CN("神秘守护");
static const u8 sLblMist[] = CN("白雾");
static const u8 sLblStealthRock[] = CN("隐形岩");
static const u8 sLblSpikes[] = CN("撒菱");
static const u8 sLblTSpikes[] = CN("毒菱");
static const u8 sLblStickyWeb[] = CN("黏黏网");
static const u8 sLblSteelSurge[] = CN("钢铁阵法");
static const u8 sLblPsychicSupp[] = CN("精神压制");
static const u8 sLblNothing[] = CN("场上没有效果");
static const u8 sLblRemainA[] = CN("剩余");
static const u8 sLblRemainB[] = CN("回合");

//宝可梦身上的回合性状态 (随 L/R 切换查看对象变化)
static const u8 sStEncore[] = CN("再来一次");
static const u8 sStDisable[] = CN("定身法");
static const u8 sStTaunt[] = CN("挑衅");
static const u8 sStHealBlock[] = CN("回复封锁");
static const u8 sStEmbargo[] = CN("查封");
static const u8 sStMagnetRise[] = CN("电磁飘浮");
static const u8 sStTelekinesis[] = CN("意念移物");
static const u8 sStSyrupy[] = CN("满身糖");
static const u8 sStFutureAttack[] = CN("未来攻击");
static const u8 sStRecharge[] = CN("反作用力");
static const u8 sStUproar[] = CN("吵闹");
static const u8 sStBound[] = CN("束缚");
static const u8 sStBide[] = CN("忍耐");
static const u8 sStDestinyBond[] = CN("同命");
static const u8 sStNightmare[] = CN("恶梦");
static const u8 sStCurse[] = CN("诅咒");
static const u8 sStTorment[] = CN("无理取闹");
static const u8 sStCritBoost[] = CN("易中要害");
static const u8 sStTransform[] = CN("变身");
static const u8 sStCharge[] = CN("充电");
static const u8 sStSmackDown[] = CN("击落");
static const u8 sStMinimize[] = CN("变小");
static const u8 sStLeechSeed[] = CN("寄生种子");
static const u8 sStImprison[] = CN("封印");
static const u8 sStIngrain[] = CN("扎根");
static const u8 sStAquaRing[] = CN("水流环");
static const u8 sStIdentified[] = CN("被识破");
static const u8 sStLockOn[] = CN("锁定");
static const u8 sStPerishSong[] = CN("终焉之歌");
static const u8 sStSaltCure[] = CN("盐腌");
static const u8 sStAuroraVeil[] = CN("极光幕");
static const u8 sStRainbow[] = CN("彩虹");
static const u8 sStSeaOfFire[] = CN("火海");
static const u8 sStSwamp[] = CN("湿地");

static const struct TextColor ALIGNED(4) sColorNormal =
{
	.bgColor = TEXT_COLOR_TRANSPARENT,
	.fgColor = TEXT_COLOR_DARK_GREY,
	.shadowColor = TEXT_COLOR_LIGHT_GREY,
};

//下降倍率数字用的朱紫式橙色: fg 指向 BG 调色板 15 的空槽 12 (在加载调色板时覆写为橙)
static const struct TextColor ALIGNED(4) sColorDrop =
{
	.bgColor = TEXT_COLOR_TRANSPARENT,
	.fgColor = 12,
	.shadowColor = TEXT_COLOR_LIGHT_GREY,
};

static const u16 sBgColor[] = { RGB_WHITE };

static const struct BgTemplate sBgTemplates[] =
{
	{
		.bg = BI_BG,
		.charBaseIndex = 0,
		.mapBaseIndex = 31,
		.screenSize = 0,
		.paletteMode = 0,
		.priority = 0,
		.baseTile = 0,
	},
};

static const struct WindowTemplate ALIGNED(4) sWindowTemplates[] =
{
	[WIN_HEADER] =
	{
		.bg = BI_BG, .tilemapLeft = 1, .tilemapTop = 1, .width = 19, .height = 4,
		.paletteNum = 15, .baseBlock = 1,
	},
	[WIN_FIELD] =
	{
		.bg = BI_BG, .tilemapLeft = 1, .tilemapTop = 7, .width = 10, .height = 12,
		.paletteNum = 15, .baseBlock = 77,
	},
	[WIN_STATS] =
	{
		.bg = BI_BG, .tilemapLeft = 13, .tilemapTop = 7, .width = 16, .height = 12,
		.paletteNum = 15, .baseBlock = 197,
	},
	[WIN_INFO] =
	{
		.bg = BI_BG, .tilemapLeft = 22, .tilemapTop = 1, .width = 7, .height = 2,
		.paletteNum = 15, .baseBlock = 389,
	},
	DUMMY_WIN_TEMPLATE
};

static struct BIMenu* BI_Get(u8 taskId)
{
	return (struct BIMenu*) (((u32) (u16) gTasks[taskId].tStateHi << 16) | (u16) gTasks[taskId].tStateLo);
}

static void BI_Set(u8 taskId, struct BIMenu* d)
{
	gTasks[taskId].tStateLo = (u32) d & 0xFFFF;
	gTasks[taskId].tStateHi = ((u32) d >> 16) & 0xFFFF;
}

static void BI_Print(u8 windowId, u8 font, u8 x, u8 y, const struct TextColor* color, const u8* str)
{
	WindowPrint(windowId, font, x, y, color, TEXT_SPEED_FF, str);
}

//============================ 边框(同调试菜单) ============================

enum
{
	FT_TL, FT_T, FT_TR,
	FT_L, FT_R,
	FT_BL, FT_B, FT_BR,
	FT_COUNT
};

static bool8 BI_FramePixel(u32 tile, u32 x, u32 y)
{
	bool8 atRight = x >= 6, atLeft = x <= 1, atBottom = y >= 6, atTop = y <= 1;

	switch (tile) {
		case FT_T:	return atBottom;
		case FT_B:	return atTop;
		case FT_L:	return atRight;
		case FT_R:	return atLeft;
		case FT_TL:	return atRight && atBottom;
		case FT_TR:	return atLeft && atBottom;
		case FT_BL:	return atRight && atTop;
		default:	return atLeft && atTop;
	}
}

static void BI_LoadFrameTiles(void)
{
	u32 tiles[FT_COUNT][8];

	for (u32 t = 0; t < FT_COUNT; ++t)
	{
		for (u32 y = 0; y < 8; ++y)
		{
			u32 row = 0;

			for (u32 x = 0; x < 8; ++x)
			{
				if (BI_FramePixel(t, x, y))
					row |= 2u << (4 * x);
			}
			tiles[t][y] = row;
		}
	}

	CpuCopy16(tiles, (void*) (VRAM + BI_FRAME_TILE * 32), sizeof(tiles));
}

static void BI_DrawFrame(u8 x0, u8 y0, u8 x1, u8 y1)
{
	u8 w = x1 - x0 - 1;
	u8 h = y1 - y0 - 1;

	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_T, x0 + 1, y0, w, 1, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_B, x0 + 1, y1, w, 1, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_L, x0, y0 + 1, 1, h, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_R, x1, y0 + 1, 1, h, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_TL, x0, y0, 1, 1, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_TR, x1, y0, 1, 1, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_BL, x0, y1, 1, 1, BI_FRAME_PAL);
	FillBgTilemapBufferRect(BI_BG, BI_FRAME_TILE + FT_BR, x1, y1, 1, 1, BI_FRAME_PAL);
}

static void BI_DrawAllFrames(void)
{
	BI_LoadFrameTiles();
	BI_DrawFrame(0, 0, 20, 5);
	BI_DrawFrame(21, 0, 29, 3);
	BI_DrawFrame(0, 6, 11, 19);
	BI_DrawFrame(12, 6, 29, 19);
	CopyBgTilemapBufferToVram(BI_BG);
}

//============================ 场上效果列表 ============================

static void BI_AddField(struct BIMenu* d, u8 turns, const u8* label)
{
	if (d->fieldCount >= BI_MAX_FIELDS)
		return;

	StringCopy(d->labels[d->fieldCount], label);
	d->items[d->fieldCount].name = d->labels[d->fieldCount];
	d->items[d->fieldCount].id = d->fieldCount;
	d->turns[d->fieldCount] = turns;
	++d->fieldCount;
}

static void BI_AddSideField(struct BIMenu* d, u8 side, u8 turns, const u8* label)
{
	u8 buf[BI_LABEL_LEN];

	StringCopy(buf, side == 0 ? sLblAlly : sLblFoe);
	StringAppend(buf, label);
	BI_AddField(d, turns, buf);
}

static void BI_RebuildFieldList(struct BIMenu* d)
{
	u8 side;

	d->fieldCount = 0;

	//天气 (原始天气优先于普通天气; 持续 0 回合 = 永久)
	if (gBattleWeather & WEATHER_ANY)
	{
		const u8* wx;
		u8 duration = gWishFutureKnock.weatherDuration;

		if (gBattleWeather & WEATHER_SUN_PRIMAL)
			wx = sWxHarshSun;
		else if (gBattleWeather & WEATHER_RAIN_PRIMAL)
			wx = sWxHeavyRain;
		else if (gBattleWeather & WEATHER_AIR_CURRENT_PRIMAL)
			wx = sWxTurbulence;
		else if (gBattleWeather & WEATHER_SUN_ANY)
			wx = sWxSun;
		else if (gBattleWeather & WEATHER_RAIN_ANY)
			wx = sWxRain;
		else if (gBattleWeather & WEATHER_SANDSTORM_ANY)
			wx = sWxSandstorm;
		else if (gBattleWeather & WEATHER_HAIL_ANY)
			wx = sWxSnow;
		else
			wx = sWxFog;

		BI_AddField(d, duration != 0 ? duration : BI_PERM, wx);
	}

	if (gTerrainType != 0 && gTerrainType < ARRAY_COUNT(sTerrainNames) && sTerrainNames[gTerrainType] != NULL)
		BI_AddField(d, gNewBS->TerrainTimer, sTerrainNames[gTerrainType]);

	if (gNewBS->TrickRoomTimer != 0)
		BI_AddField(d, gNewBS->TrickRoomTimer, sLblTrickRoom);
	if (gNewBS->MagicRoomTimer != 0)
		BI_AddField(d, gNewBS->MagicRoomTimer, sLblMagicRoom);
	if (gNewBS->WonderRoomTimer != 0)
		BI_AddField(d, gNewBS->WonderRoomTimer, sLblWonderRoom);
	if (gNewBS->GravityTimer != 0)
		BI_AddField(d, gNewBS->GravityTimer, sLblGravity);

	//只显示当前查看宝可梦所在侧的场地状态 (对手侧的墙壁/陷阱对我方信息屏无意义, 不显示)
	for (side = SIDE(d->battler); side < NUM_BATTLE_SIDES; ++side)
	{
		struct SideTimer* st = &gSideTimers[side];

		if (gNewBS->TailwindTimers[side] != 0)
			BI_AddSideField(d, side, gNewBS->TailwindTimers[side], sLblTailwind);
		if (st->reflectTimer != 0)
			BI_AddSideField(d, side, st->reflectTimer, sLblReflect);
		if (st->lightscreenTimer != 0)
			BI_AddSideField(d, side, st->lightscreenTimer, sLblLightScreen);
		if (gNewBS->AuroraVeilTimers[side] != 0)
			BI_AddSideField(d, side, gNewBS->AuroraVeilTimers[side], sStAuroraVeil);
		if (st->safeguardTimer != 0)
			BI_AddSideField(d, side, st->safeguardTimer, sLblSafeguard);
		if (st->mistTimer != 0)
			BI_AddSideField(d, side, st->mistTimer, sLblMist);
		if (gNewBS->RainbowTimers[side] != 0)
			BI_AddSideField(d, side, gNewBS->RainbowTimers[side], sStRainbow);
		if (gNewBS->SeaOfFireTimers[side] != 0)
			BI_AddSideField(d, side, gNewBS->SeaOfFireTimers[side], sStSeaOfFire);
		if (gNewBS->SwampTimers[side] != 0)
			BI_AddSideField(d, side, gNewBS->SwampTimers[side], sStSwamp);

		if (st->srAmount != 0)
			BI_AddSideField(d, side, BI_PERM, sLblStealthRock);
		if (st->spikesAmount != 0)
			BI_AddSideField(d, side, BI_PERM, sLblSpikes);
		if (st->tspikesAmount != 0)
			BI_AddSideField(d, side, BI_PERM, sLblTSpikes);
		if (st->stickyWeb != 0)
			BI_AddSideField(d, side, BI_PERM, sLblStickyWeb);
		if (st->steelsurge != 0)
			BI_AddSideField(d, side, BI_PERM, sLblSteelSurge);
		if (st->psychicSuppression != 0)
			BI_AddSideField(d, side, BI_PERM, sLblPsychicSupp);
	}

	// ============ 当前查看宝可梦身上的状态 ============
	{
		u8 b = d->battler;
		u32 s2 = gBattleMons[b].status2;
		u32 s3 = gStatuses3[b];
		struct DisableStruct* dis = &gDisableStructs[b];

		if (dis->encoredMove != MOVE_NONE && dis->encoreTimer != 0)
			BI_AddField(d, dis->encoreTimer, sStEncore);
		if (dis->disableTimer1 != 0)
			BI_AddField(d, dis->disableTimer1, sStDisable);
		if (dis->tauntTimer != 0)
			BI_AddField(d, dis->tauntTimer, sStTaunt);
		if (gNewBS->HealBlockTimers[b] != 0)
			BI_AddField(d, gNewBS->HealBlockTimers[b], sStHealBlock);
		if (gNewBS->EmbargoTimers[b] != 0)
			BI_AddField(d, gNewBS->EmbargoTimers[b], sStEmbargo);
		if (gNewBS->MagnetRiseTimers[b] != 0)
			BI_AddField(d, gNewBS->MagnetRiseTimers[b], sStMagnetRise);
		if (gNewBS->TelekinesisTimers[b] != 0)
			BI_AddField(d, gNewBS->TelekinesisTimers[b], sStTelekinesis);
		if (gNewBS->syrupBombTimers[b] != 0)
			BI_AddField(d, gNewBS->syrupBombTimers[b], sStSyrupy);
		if (gWishFutureKnock.futureSightCounter[b] != 0)
			BI_AddField(d, gWishFutureKnock.futureSightCounter[b], sStFutureAttack);
		if (s2 & STATUS2_RECHARGE)
			BI_AddField(d, dis->rechargeTimer != 0 ? dis->rechargeTimer : BI_PERM, sStRecharge);
		if (s2 & STATUS2_UPROAR)
			BI_AddField(d, (s2 & STATUS2_UPROAR) >> 4, sStUproar);
		if (s2 & STATUS2_WRAPPED)
			BI_AddField(d, (s2 & STATUS2_WRAPPED) >> 13, sStBound);
		if (s2 & STATUS2_BIDE)
			BI_AddField(d, BI_PERM, sStBide);
		if (s2 & STATUS2_DESTINY_BOND)
			BI_AddField(d, BI_PERM, sStDestinyBond);
		if (s2 & STATUS2_NIGHTMARE)
			BI_AddField(d, BI_PERM, sStNightmare);
		if (s2 & STATUS2_CURSED)
			BI_AddField(d, BI_PERM, sStCurse);
		if ((s2 & STATUS2_TORMENT) || ABILITY(b) == ABILITY_ORACLE) //神谕: 常驻无理取闹也显示
			BI_AddField(d, BI_PERM, sStTorment);
		if (s2 & STATUS2_FOCUS_ENERGY)
			BI_AddField(d, BI_PERM, sStCritBoost);
		if (s2 & STATUS2_TRANSFORMED)
			BI_AddField(d, BI_PERM, sStTransform);
		if (s3 & STATUS3_CHARGED_UP)
			BI_AddField(d, BI_PERM, sStCharge);
		if (s3 & STATUS3_SMACKED_DOWN)
			BI_AddField(d, BI_PERM, sStSmackDown);
		if (s3 & STATUS3_MINIMIZED)
			BI_AddField(d, BI_PERM, sStMinimize);
		if (s3 & STATUS3_LEECHSEED)
			BI_AddField(d, BI_PERM, sStLeechSeed);
		if (s3 & STATUS3_IMPRISONED)
			BI_AddField(d, BI_PERM, sStImprison);
		if (s3 & STATUS3_ROOTED)
			BI_AddField(d, BI_PERM, sStIngrain);
		if (s3 & STATUS3_AQUA_RING)
			BI_AddField(d, BI_PERM, sStAquaRing);
		if ((s2 & STATUS2_FORESIGHT) || (s3 & STATUS3_MIRACLE_EYED))
			BI_AddField(d, BI_PERM, sStIdentified);
		if (s3 & STATUS3_LOCKON)
			BI_AddField(d, BI_PERM, sStLockOn);
		if (s3 & STATUS3_PERISH_SONG)
			BI_AddField(d, dis->perishSongTimer != 0 ? dis->perishSongTimer : BI_PERM, sStPerishSong);
		if (gNewBS->statuses4[b] & STATUS4_SALTCURE)
			BI_AddField(d, BI_PERM, sStSaltCure);
	}

	if (d->fieldCount == 0)
		BI_AddField(d, BI_EMPTY, sLblNothing);

	CopyWindowToVram(WIN_FIELD, COPYWIN_BOTH);
}

//============================ 右上: 剩余回合 ============================

static void BI_DrawTurns(struct BIMenu* d)
{
	u8 buf[24];

	FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(1));
	if (d->cursor < d->fieldCount)
	{
		u8 turns = d->turns[d->cursor];

		if (turns == BI_PERM)
		{
			StringCopy(buf, sLblPerm);
			BI_Print(WIN_INFO, BI_FONT_SMALL, 2, 2, &sColorNormal, buf);
		}
		else if (turns != BI_EMPTY)
		{
			u8* ptr = StringCopy(buf, sLblRemainA);

			ptr = ConvertIntToDecimalStringN(ptr, turns, STR_CONV_MODE_LEFT_ALIGN, 3);
			StringAppend(ptr, sLblRemainB);
			BI_Print(WIN_INFO, BI_FONT_SMALL, 2, 2, &sColorNormal, buf);
		}
	}
	CopyWindowToVram(WIN_INFO, COPYWIN_BOTH);
}

//============================ 右下: 能力等级仪表 ============================

//仪表图形: 5x3px 箭头 / 2x2px 圆点, 用窗口原语直接画, 墨色=index 2(同文字)
#define BI_GLYPH_PITCH	7			//5px 字形 + 2px 间隔
#define BI_INK			2
#define WIN_STATS_WIDTH	128			//WIN_STATS 窗口宽 (16 tiles)

//把 6 格仪表(0级=6圆点 / +N=前N格上箭头 / -N=下箭头)画入窗口
static void BI_BlitGauge(u8 windowId, s8 stage, u8 x, u8 y)
{
	u8 slot;

	for (slot = 0; slot < BI_GAUGE_SLOTS; ++slot)
	{
		u8 sx = x + slot * BI_GLYPH_PITCH;

		if (stage > 0 && slot < stage)
		{
			FillWindowPixelRect(windowId, BI_INK, sx + 2, y, 1, 1);
			FillWindowPixelRect(windowId, BI_INK, sx + 1, y + 1, 3, 1);
			FillWindowPixelRect(windowId, BI_INK, sx, y + 2, 5, 1);
		}
		else if (stage < 0 && slot < -stage)
		{
			FillWindowPixelRect(windowId, BI_INK, sx, y, 5, 1);
			FillWindowPixelRect(windowId, BI_INK, sx + 1, y + 1, 3, 1);
			FillWindowPixelRect(windowId, BI_INK, sx + 2, y + 2, 1, 1);
		}
		else
		{
			FillWindowPixelRect(windowId, BI_INK, sx + 1, y + 1, 2, 2); //圆点
		}
	}
}

static void BI_DrawStats(struct BIMenu* d)
{
	u8 b = d->battler;
	struct BattlePokemon* bm = &gBattleMons[b];
	u8 i;

	FillWindowPixelBuffer(WIN_STATS, PIXEL_FILL(1));

	//七项能力等级仪表 (0级=6圆点 / +N=前N格上箭头 / -N=下箭头), 行尾标注当前实际倍率
	//倍率从引擎 gStatStageRatios 表实时换算 (显示与伤害计算严格一致): x2.0 / x1.0 / x0.67 / x0.25 …
	for (i = 0; i < 7; ++i)
	{
		u8 y = 4 + i * 12;
		s8 stage = (s8) bm->statStages[i] - 6;
		const u8* ratio = gStatStageRatios[stage + 6];
		u32 v100 = (ratio[0] * 200u + ratio[1]) / (ratio[1] * 2u);  //倍率x100, 四舍五入到两位小数
		u8 buf[16];
		u8* ptr = buf;

		BI_Print(WIN_STATS, BI_FONT_SMALL, 4, y, &sColorNormal, sStageLabels[i]);
		BI_BlitGauge(WIN_STATS, stage, BI_GAUGE_X, y + 5); //下移3px: 与9px小字墨迹垂直居中, 再降1px

		//倍率文本: "x" + 整数 + "." + 小数 (两位; 去尾零保一位, 2.00->2.0, 0.67->0.67, 1.50->1.5)
		//右对齐到窗口右缘 (留 2px 边距); 下降时用橙色 (参考朱紫)
		*ptr++ = CHAR_x;
		ptr = ConvertIntToDecimalStringN(ptr, v100 / 100, STR_CONV_MODE_LEFT_ALIGN, 2);
		*ptr++ = CHAR_PERIOD;
		*ptr++ = CHAR_0 + (v100 % 100) / 10;
		if (v100 % 10)
			*ptr++ = CHAR_0 + v100 % 10;
		*ptr = EOS;
		BI_Print(WIN_STATS, BI_FONT_SMALL,
			WIN_STATS_WIDTH - GetStringWidth(BI_FONT_SMALL, buf, 0) - 2, y - 1,
			stage < 0 ? &sColorDrop : &sColorNormal, buf);
	}

	CopyWindowToVram(WIN_STATS, COPYWIN_BOTH);
}

//============================ 左上: 表头 ============================

static u8 BI_CreateIcon(u16 species, s16 x, s16 y)
{
	u8 palTagIndex, spriteId, palSlot;

	if (species == SPECIES_NONE || species >= NUM_SPECIES)
		return MAX_SPRITES;

	palTagIndex = GetValidMonIconPalIndex(species);
	LoadMonIconPalette(species);
	spriteId = CreateMonIcon(species, SpriteCB_PokeIcon, x, y, 0, 0, FALSE);
	if (spriteId >= MAX_SPRITES)
		return MAX_SPRITES;

	palSlot = IndexOfSpritePaletteTag(POKE_ICON_BASE_PAL_TAG + palTagIndex);
	if (palSlot != 0xFF)
		gSprites[spriteId].oam.paletteNum = palSlot;
	gSprites[spriteId].oam.priority = 0;
	gSprites[spriteId].invisible = FALSE;
	return spriteId;
}

static void BI_DestroyIcon(u8* spriteId)
{
	if (*spriteId < MAX_SPRITES)
		DestroyMonIcon(&gSprites[*spriteId]);

	*spriteId = MAX_SPRITES;
}

static const u8 sHelpText[] = CN("L/R: 切换  B: 退出");

static void BI_DrawHeader(struct BIMenu* d)
{
	u8* h = d->header;

	h[0] = CHAR_0 + d->battler;
	h[1] = EOS;
	StringAppend(h, gBDText_BattlerSep);
	StringAppend(h, gBattleMons[d->battler].nickname);

	FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
	BI_Print(WIN_HEADER, BI_FONT, 38, 3, &sColorNormal, h);
	BI_Print(WIN_HEADER, BI_FONT_SMALL, 38, 20, &sColorNormal, sHelpText);
	CopyWindowToVram(WIN_HEADER, COPYWIN_BOTH);

	BI_DestroyIcon(&d->headerIcon);
	d->headerIcon = BI_CreateIcon(gBattleMons[d->battler].species, BI_HEADER_ICON_X, BI_HEADER_ICON_Y);
}

//============================ 列表菜单 ============================

//moveCursorFunc 只拿得到列表菜单自己的任务 id, 用文件级静态把宿主任务 id 带进来
//(本屏同时只会有一份实例)
static u8 sBI_TaskId;

static void BI_ListCursorFunc(s32 itemIndex, bool8 onInit, unusedArg struct ListMenu* list)
{
	struct BIMenu* d = BI_Get(sBI_TaskId);

	if (!onInit)
		PlaySE(SE_SELECT);

	d->cursor = itemIndex;
	BI_DrawTurns(d);
}

static void BI_OpenFieldList(struct BIMenu* d, u16 scroll, u16 row)
{
	struct ListMenuTemplate template = {0};

	template.items = d->items;
	template.moveCursorFunc = BI_ListCursorFunc;
	template.itemPrintFunc = NULL;
	template.totalItems = d->fieldCount;
	template.maxShowed = d->fieldCount < 6 ? d->fieldCount : 6;
	template.windowId = WIN_FIELD;
	template.header_X = 0;
	template.item_X = 8;
	template.cursor_X = 0;
	template.upText_Y = 1;
	template.cursorPal = 2;
	template.fillValue = 1;
	template.cursorShadowPal = 3;
	template.lettersSpacing = 0;
	template.itemVerticalPadding = 2;
	template.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
	template.fontId = BI_FONT;
	template.cursorKind = 0;

	if (d->listTaskId != BI_NO_TASK)
		DestroyListMenuTask(d->listTaskId, NULL, NULL);
	d->listTaskId = ListMenuInit(&template, scroll, row);
	CopyWindowToVram(WIN_FIELD, COPYWIN_BOTH);
}

//============================ 输入 ============================

static void BI_ChangeBattler(struct BIMenu* d, s8 delta)
{
	u16 scroll = 0, row = 0;

	d->battler = (d->battler + gBattlersCount + delta) % gBattlersCount;
	BI_DrawHeader(d);
	BI_DrawStats(d);

	//状态列表是跟着查看对象走的: 重建并尽量保持光标位置
	if (d->listTaskId != BI_NO_TASK)
	{
		DestroyListMenuTask(d->listTaskId, &scroll, &row);
		d->listTaskId = BI_NO_TASK;
	}
	BI_RebuildFieldList(d);
	if (scroll >= d->fieldCount || row >= d->fieldCount)
	{
		scroll = 0;
		row = 0;
	}
	BI_OpenFieldList(d, scroll, row);
}

static void Task_BIInput(u8 taskId)
{
	struct BIMenu* d = BI_Get(taskId);

	if (JOY_NEW(SELECT_BUTTON | B_BUTTON))
	{
		BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, 0);
		gTasks[taskId].func = Task_BIFadeOut;
		return;
	}

	if (JOY_NEW(R_BUTTON))
		BI_ChangeBattler(d, 1);
	else if (JOY_NEW(L_BUTTON))
		BI_ChangeBattler(d, -1);

	ListMenu_ProcessInput(d->listTaskId);
}

static void Task_BIFadeIn(u8 taskId)
{
	if (!gPaletteFade->active)
		gTasks[taskId].func = Task_BIInput;
}

static void Task_BIFadeOut(u8 taskId)
{
	struct BIMenu* d;

	if (gPaletteFade->active)
		return;

	d = BI_Get(taskId);
	BI_DestroyIcon(&d->headerIcon);
	if (d->listTaskId != BI_NO_TASK)
		DestroyListMenuTask(d->listTaskId, NULL, NULL);

	FreeAllWindowBuffers();
	Free(d);
	DestroyTask(taskId);
	SetMainCallback2(ReshowBattleScreenAfterMenu);
}

static void VBlankCB_BattleInfo(void)
{
	LoadOam();
	ProcessSpriteCopyRequests();
	TransferPlttBuffer();
}

static void MainCB2_BattleInfo(void)
{
	RunTasks();
	AnimateSprites();
	BuildOamBuffer();
	DoScheduledBgTilemapCopiesToVram();
	UpdatePaletteFade();
}

static void CB2_BattleInfoMenu(void)
{
	struct BIMenu* d;
	u8 taskId;

	switch (gMain.state)
	{
	case 0:
		SetVBlankCallback(NULL);
		SetHBlankCallback(NULL);
		DmaFill16(3, 0, VRAM, VRAM_SIZE);
		DmaFill32(3, 0, OAM, OAM_SIZE);
		DmaFill16(3, 0, PLTT, PLTT_SIZE);
		gMain.state++;
		break;
	case 1:
		ScanlineEffect_Stop();
		DeactivateAllTextPrinters();
		FreeAllWindowBuffers();
		ResetTasks();
		ResetSpriteData();
		ResetTempTileDataBuffers();
		ResetPaletteFade();
		FreeAllSpritePalettes();
		d = AllocZeroed(sizeof(struct BIMenu));
		if (d == NULL)
		{
			FreeAllWindowBuffers();
			SetMainCallback2(ReshowBattleScreenAfterMenu);
			break;
		}
		taskId = CreateTask(Task_BIFadeIn, 0);
		BI_Set(taskId, d);
		sBI_TaskId = taskId;
		d->battler = 0;
		d->cursor = 0;
		d->listTaskId = BI_NO_TASK;
		d->headerIcon = MAX_SPRITES;
		for (u32 i = 0; i < gBattlersCount; ++i)
		{
			if (gBattlerControllerFuncs[i] == Controller_BIWaitForInfo)
			{
				d->battler = i;
				break;
			}
		}
		gMain.state++;
		break;
	case 2:
		ResetBgsAndClearDma3BusyFlags(0);
		InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
		ChangeBgX(BI_BG, 0, 0);
		ChangeBgY(BI_BG, 0, 0);
		gMain.state++;
		break;
	case 3:
		LoadPalette(sBgColor, 0, sizeof(sBgColor));
		LoadPalette(stdpal_get(0), 0xF0, 0x20);
		gPlttBufferUnfaded[0xF0 + 12] = RGB(31, 17, 0);  //槽12 -> 朱紫式橙 #FF8800 (下降倍率数字用)
		gMain.state++;
		break;
	case 4:
		SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
		SetGpuReg(REG_OFFSET_BLDCNT, 0);
		SetGpuReg(REG_OFFSET_BLDALPHA, 0);
		SetGpuReg(REG_OFFSET_BLDY, 0);
		ShowBg(BI_BG);
		InitWindows(sWindowTemplates);
		DeactivateAllTextPrinters();
		for (u32 i = WIN_HEADER; i <= WIN_INFO; ++i)
		{
			FillWindowPixelBuffer(i, PIXEL_FILL(1));
			PutWindowTilemap(i);
			CopyWindowToVram(i, COPYWIN_BOTH);
		}
		BI_DrawAllFrames();
		gMain.state++;
		break;
	case 5:
		taskId = FindTaskIdByFunc(Task_BIFadeIn);
		d = BI_Get(taskId);
		BI_RebuildFieldList(d);
		BI_OpenFieldList(d, 0, 0);
		BI_DrawHeader(d);
		BI_DrawStats(d);
		BI_DrawTurns(d);
		BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
		gMain.state++;
		break;
	case 6:
		SetVBlankCallback(VBlankCB_BattleInfo);
		SetMainCallback2(MainCB2_BattleInfo);
		break;
	}
}

static void Controller_BIWaitForInfo(void)
{
	if (gMain.callback2 == BattleMainCB2 && !gPaletteFade->active)
	{
		if (gBattleOutcome != 0)
			PlayerBufferExecCompleted();
		else
			PlayerHandleChooseAction();
	}
}

static void Controller_BIFadeOut(void)
{
	if (!gPaletteFade->active)
	{
		SetMainCallback2(CB2_BattleInfoMenu);
		gBattlerControllerFuncs[gActiveBattler] = Controller_BIWaitForInfo;
	}
}

void BattleInfoMenu_Open(void)
{
	PlaySE(SE_SELECT);
	BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, 0);
	gBattlerControllerFuncs[gActiveBattler] = Controller_BIFadeOut;
}

#endif //BATTLE_INFO_MENU
