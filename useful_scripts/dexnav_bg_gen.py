# -*- coding: utf-8 -*-
"""生成图鉴导航(DexNav)界面「Pinyin / NewBag 浅色风格」背景 DexNavBG.png (v2)。

用法:
    python -I useful_scripts/dexnav_bg_gen.py

产出:
    graphics/DexNav/DexNavBG.png  (240x160 4bpp 16色)

风格严格对齐 sPinyinNamingScreenBackground + NB_BG, 并保留原版构图的线条语言:
 - 天蓝底色 #6A9CD5 / 白面板 #FFFFFF / 墨色描边 #393939 / 深蓝 #5A82C8 / 奶油 #F6EEC5
 - 线条细节(取自旧图构图): 顶带下 1px 白分隔行(y14)、场地蓝斜向色带(旧红斜条位)、
   左缘 1px 淡蓝竖线(x0)、面板右内侧分割线(x155 灰/x156 淡)、面板下白色强调短条、
   卡片头带与标签条间 1px 白分隔行(y47)、数值块灰框(墨框会吃黑字, 故用灰)

文字防遮挡(与 src/dexnav.c 窗口/打印坐标逐一对齐):
 - 烘焙「搜索」标题左移 30px(x126..152), 避开右对齐连锁文字(最宽起于 x~179)
 - 标题的灰▣图标删除(原位 x176..182 正处连锁文字路径)
 - 数值块顶边不加框行: 黑字首行落在白卡片底上(旧图为暗条, 会吃字)
 - 深蓝标签条矩形取自旧图暗底 bbox, 白字核心逐像素回贴, 位置分毫不差

布局锚点: WIN_MAP_NAME(0,0)/WIN_CHAIN_LENGTH(22,0) 顶栏; WIN_WATER y16..31;
图标格 x=4+24n, 水上 y22..79 / 陆地 y94..151; WIN_SPECIES y16..39, 属性 y32..47;
右栏 4 组标签条+数值块 y48..152。Palette_Only 洞穴/室内换色板只覆写索引 1..6,
新图不使用这些索引 → 换色无副作用。
"""
import io
import os
import subprocess
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "graphics", "DexNav", "DexNavBG.png")
OUT = SRC
PREVIEW = r"C:\Users\HG006790\AppData\Local\Temp\dexnav_new_preview.png"

# ---- 调色板 (16 项; 索引 0 = grit 透明键, 1..6 保留旧暗色值且新图不用 → 环境换色板无副作用;
#      12/15 运行时被 LoadMenuElementsPalette / Menu_LoadStdPalAt 覆写) ----
PAL = [
    (0, 255, 0),      # 0 透明键(不用)
    (31, 31, 31),     # 1..6 保留旧值(不用; 供 Palette_Only 换色, 见 LoadDexNavBgGfx)
    (255, 255, 255),  # 2
    (239, 29, 45),    # 3
    (39, 45, 50),     # 4
    (27, 31, 35),     # 5
    (253, 253, 253),  # 6
    (255, 255, 255),  # 7 白(面板 / 白字 / 分隔线)
    (57, 57, 57),     # 8 墨 #393939(描边)
    (90, 130, 200),   # 9 深蓝 #5A82C8(顶带 / 标签条 / 头带)
    (106, 156, 213),  # 10 天蓝 #6A9CD5(场地底色 / 斜向色带)
    (246, 238, 197),  # 11 奶油 #F6EEC5(数值块面)
    (255, 255, 255),  # 12 (运行时覆写)
    (173, 173, 173),  # 13 灰 #ADADAD(数值块灰框 / 分割线)
    (216, 228, 244),  # 14 淡蓝 #D8E4F4(左缘竖线 / 分割线高光)
    (255, 255, 255),  # 15 (运行时覆写)
]
WHITE, INK, DEEP, FIELD, CREAM, GREY, PALE = 7, 8, 9, 10, 11, 13, 14

W, H = 240, 160

# 右栏 4 组 (标签条 y0, y1, 数值块面 y0, y1) —— 标签条 y 覆盖烘焙文字实际行:
# 搜索等级 49..57 / 出现方式 74..82 / 隐藏特性 98..106 / 携带道具 122..130 (旧图实测)
STRIP_PILL_YS = [(48, 58, 60, 72), (74, 83, 84, 96), (98, 107, 108, 120), (122, 131, 132, 152)]


def rounded_panel(a, x0, y0, x1, y1, border, face, cut=FIELD):
    """NB 式面板: 1px 描边 + 四角切角露底 + 内面填充。"""
    for x in range(x0 + 1, x1):
        a[y0][x] = a[y1][x] = border
    for y in range(y0 + 1, y1):
        a[y][x0] = a[y][x1] = border
    a[y0][x0] = a[y0][x1] = a[y1][x0] = a[y1][x1] = cut
    for y in range(y0 + 1, y1):
        for x in range(x0 + 1, x1):
            a[y][x] = face


def open_top_block(a, fx0, fy0, fx1, fy1, border, face, cut):
    """数值块: 顶边不加框(黑字首行不落框上), 左右+底 1px 灰框, 上角切角露底。"""
    for y in range(fy0, fy1 + 1):
        a[y][fx0 - 1] = border
        if fx1 + 1 <= 237:
            a[y][fx1 + 1] = border
    for x in range(fx0, fx1 + 1):
        a[fy1 + 1][x] = border
    a[fy0][fx0 - 1] = cut
    if fx1 + 1 <= 237:
        a[fy0][fx1 + 1] = cut
    for y in range(fy0, fy1 + 1):
        for x in range(fx0, fx1 + 1):
            a[y][x] = face


def fill_rect(a, x0, y0, x1, y1, c):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            a[y][x] = c


def old_bbox(px, pred, x0, y0, x1, y1):
    pts = [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if pred(px[x, y])]
    if not pts:
        return None
    xs = [p[0] for p in pts]
    ys = [p[1] for p in pts]
    return (min(xs), min(ys), max(xs), max(ys))


def load_original_px():
    """读取 git HEAD 里的原始旧图(暗红版)做提取源; 不读工作区文件(它会被本脚本覆盖)。"""
    rel = os.path.relpath(SRC, ROOT).replace("\\", "/")
    data = subprocess.run(["git", "-C", ROOT, "show", f"HEAD:{rel}"],
                          capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(data)).load()


def gen_background():
    px = load_original_px()
    a = [[FIELD] * W for _ in range(H)]

    # 1) 顶部深蓝横带 y0..13 + 场地蓝斜向色带(旧红斜条构图) + y14 白分隔行
    fill_rect(a, 0, 0, 239, 13, DEEP)
    for y in range(0, 14):
        fill_rect(a, 40 + y, y, 100 + y, y, FIELD)
    fill_rect(a, 0, 14, 239, 14, WHITE)

    # 2) 左侧标签带(深蓝) + 白面板(墨框圆角, 两块等高 53 行) + 面板右内侧分割线 + 面板下白色强调短条
    fill_rect(a, 0, 16, 158, 31, DEEP)   # 水面标签带 (C 白字 y16..26)
    fill_rect(a, 0, 87, 158, 100, DEEP)  # 陆地标签带 (C 白字 y88..98)
    rounded_panel(a, 1, 32, 158, 84, INK, WHITE)
    rounded_panel(a, 1, 101, 158, 153, INK, WHITE)
    for y0, y1 in ((33, 83), (102, 152)):
        for y in range(y0, y1 + 1):
            a[y][155] = GREY
            a[y][156] = PALE
    fill_rect(a, 2, 85, 157, 86, WHITE)    # 水面板下强调条
    fill_rect(a, 2, 154, 157, 155, WHITE)  # 陆面板下强调条

    # 3) 左缘 1px 淡蓝竖线(压在标签带与面板左框上, 同旧图淡色边条)
    for y in range(16, 156):
        a[y][0] = PALE

    # 4) 右侧白色大卡片 + 顶部深蓝头带(y17..46) + y47 白分隔行
    rounded_panel(a, 160, 16, 238, 155, INK, WHITE)
    fill_rect(a, 161, 17, 237, 46, DEEP)
    fill_rect(a, 161, 47, 237, 47, WHITE)

    # 5) 右栏 4 组: 深蓝标签条(矩形=旧图暗底∪白字 bbox, 白字核心回贴) + 奶油数值块(灰框, 顶边开口)
    strip_text_cores = []
    for (sy0, sy1, fy0, fy1) in STRIP_PILL_YS:
        bg_box = old_bbox(px, lambda v: v in (1, 4), 160, sy0, 239, sy1)
        core_box = old_bbox(px, lambda v: v in (2, 6), 160, sy0, 239, sy1)
        if bg_box is None and core_box is None:
            continue
        box = (min(bg_box[0], core_box[0]), min(bg_box[1], core_box[1]),
               max(bg_box[2], core_box[2]), max(bg_box[3], core_box[3]))
        fill_rect(a, max(box[0], 161), box[1], min(box[2], 237), box[3], DEEP)
        for y in range(sy0, sy1 + 1):
            for x in range(160, 240):
                if px[x, y] in (2, 6):
                    strip_text_cores.append((x, y))

        face_box = old_bbox(px, lambda v: v in (2, 6), 160, fy0, 239, fy1)
        if face_box is None:
            continue
        open_top_block(a, face_box[0], face_box[1], min(face_box[2], 236), face_box[3], GREY, CREAM, WHITE)

    # 6) 烘焙白字回贴: 标签条白字核心 + 顶部「搜索」标题与小图标(原版位置原样保留:
    #    搜索 x155..174 白字; 灰图标 x177..185 = 浅灰框→灰, 深灰内芯→墨, 白高光→白)
    for x, y in strip_text_cores:
        a[y][x] = WHITE
    for y in range(0, 14):
        for x in range(155, 186):
            v = px[x, y]
            if v == 2:
                a[y][x] = WHITE
            elif v == 12:
                a[y][x] = GREY
            elif v == 13:
                a[y][x] = INK

    im = Image.new("P", (W, H))
    im.putdata([a[y][x] for y in range(H) for x in range(W)])
    im.putpalette([c for rgb in PAL for c in rgb])
    im.save(OUT)
    print("wrote", OUT)
    return im


def preview(im):
    """预览: 2x 放大 + 模拟 C 侧文字(白字/黑字, 按实际打印坐标)人工核对。"""
    big = im.convert("RGB").resize((W * 2, H * 2), Image.NEAREST)
    draw = ImageDraw.Draw(big)
    try:
        f9 = ImageFont.truetype(r"C:\Windows\Fonts\simsun.ttc", 12)
        f11 = ImageFont.truetype(r"C:\Windows\Fonts\simsun.ttc", 14)
    except Exception:
        f9 = f11 = None
    INKC, WHITEC = (57, 57, 57), (255, 255, 255)

    def txt(x, y, s, color, big_font=False):
        draw.text((x * 2 + 1, y * 2 + 1), s, fill=color, font=f11 if big_font else f9)

    # 顶栏: 地点名(左) 连锁(右对齐至 x232, 与烘焙标题检查避让) 标题已烘焙(x126..152)
    txt(2, 0, "1号道路", WHITEC)
    t = "连锁: 012"
    txt(232 - 52, 0, t, WHITEC)
    # 左标签带(C 白字)
    txt(5, 16, "水中宝可梦", WHITEC)
    txt(5, 88, "陆地宝可梦", WHITEC)
    # 图标占位
    for cy in (38, 63, 110, 135):
        for i in range(6):
            cx = 20 + i * 24
            draw.ellipse(((cx - 12) * 2, (cy - 12) * 2, (cx + 12) * 2, (cy + 12) * 2),
                         fill=(250, 210, 80), outline=INKC)
    # 右栏: 物种名 + 属性 + 数值(C 黑字, 按打印坐标)
    txt(186, 19, "皮卡丘", WHITEC)
    draw.rectangle((165 * 2, 36 * 2, 196 * 2, 51 * 2), fill=(250, 190, 90), outline=INKC)
    draw.rectangle((201 * 2, 36 * 2, 232 * 2, 51 * 2), fill=(160, 200, 250), outline=INKC)
    txt(164, 59, "255", INKC, True)
    txt(164, 83, "走路", INKC, True)
    txt(164, 107, "激流", INKC, True)
    txt(164, 130, "苹果", INKC, True)
    txt(164, 141, "金珠", INKC, True)
    big.save(PREVIEW)
    print("preview", PREVIEW)


if __name__ == "__main__":
    preview(gen_background())
