# -*- coding: utf-8 -*-
"""生成拼音命名画面「宝可梦火红风格」背景 + 重着色光标精灵。

用法:
    python -I useful_scripts/pinyin_bg_gen.py

产出:
    graphics/pinyin/pinyin/background/sPinyinNamingScreenBackground.png  (256x160 4bpp <=16色)
    graphics/pinyin/pinyin/cursor_*/sPinyinCursor*.png                   (同形状重着色)

风格参照 pokefirered naming_screen (蓝底 #6A9CD5 / 白键 / 墨色描边 / 黄高亮)。
键位矩形与 pinyin_naming_screen.c 中的 C 绘制坐标严格对齐,勿改坐标。
"""
import os
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GFX = os.path.join(ROOT, "graphics", "pinyin", "pinyin")

# ---- 调色板(背景, <=16 项) ----
BG_PAL = [
    (106, 156, 213),  # 0 蓝底(transparent/backdrop, FRLG命名画面蓝)
    (255, 255, 255),  # 1 白(键面/面板)
    (57, 57, 57),     # 2 墨色(描边)
    (139, 139, 131),  # 3 灰(次级描边)
    (197, 189, 180),  # 4 暖灰(键右下内斜面)
    (230, 222, 90),   # 5 黄(高亮强调)
    (189, 164, 32),   # 6 金(黄色按钮斜面)
    (246, 238, 197),  # 7 米白(动作按钮面)
    (90, 130, 200),   # 8 深蓝(标题横带)
]
BLUE, WHITE, INK, GRAY, WARM, YELLOW, GOLD, CREAM, BAND = range(9)
BG_PAL = BG_PAL + [(255, 255, 255)] * (16 - len(BG_PAL))

W, H = 256, 160


def new_canvas():
    a = [[BLUE] * W for _ in range(H)]
    return a


def panel(a, x0, y0, x1, y1, face=WHITE, bevel=WARM, hi=WHITE, cut=(True, True, True, True)):
    """火红式圆角面板/键: 墨色描边 + 1px切角 + 左上高光/右下斜面。
    cut=(左上,右上,左下,右下); 相邻框共享描边列的一侧不切角, 保证条带连续。"""
    for x in range(x0, x1 + 1):
        a[y0][x] = INK
        a[y1][x] = INK
    for y in range(y0, y1 + 1):
        a[y][x0] = INK
        a[y][x1] = INK
    if cut[0]:
        a[y0][x0] = BLUE
    if cut[1]:
        a[y0][x1] = BLUE
    if cut[2]:
        a[y1][x0] = BLUE
    if cut[3]:
        a[y1][x1] = BLUE
    for y in range(y0 + 1, y1):
        for x in range(x0 + 1, x1):
            a[y][x] = face
    for x in range(x0 + 1, x1):
        a[y0 + 1][x] = hi
        a[y1 - 1][x] = bevel
    for y in range(y0 + 1, y1):
        a[y][x0 + 1] = hi
        a[y][x1 - 1] = bevel


def gen_background():
    a = new_canvas()
    # 1) 顶部标题横带: 高度=整行文字(16px, y=0..15), 标题/LR翻页提示白字画在其上
    for y in range(0, 16):
        for x in range(0, 240):
            a[y][x] = BAND
    # 2) 输入目标图标面板(玩家/PC/宝可梦图标精灵画在其上; 图标中心C侧y=32 -> 跨y=16..47)
    panel(a, 2, 16, 62, 47)
    # 3) 文字输入面板(WIN_TEXT_ENTRY x=64..199,y=24..39 + 下划线y=39)
    panel(a, 64, 22, 201, 41)
    # 4) 候选字键 13格 (19+i*15, 65)-(32+i*15, 81) — 原尺寸, 格间1px蓝底间隔
    for i in range(13):
        x0 = 19 + i * 15
        panel(a, x0, 65, x0 + 13, 81)
    # 5) 键盘 3行x10键 (19+i*15, 84/103/122)-(32+i*15, 100/119/138) — 行间2px间隔
    for y0, y1 in ((84, 100), (103, 119), (122, 138)):
        for i in range(10):
            x0 = 19 + i * 15
            panel(a, x0, y0, x0 + 13, y1)
    # 6) 模式按钮 PY/ABC/符号 + 动作按钮 退格/OK (米白面+金色斜面)
    #    五钮统一 37x17, 2px 间隔 (2026-11-29 加宽以容纳「拼音」32px 标签)
    panel(a, 19, 141, 55, 157)
    panel(a, 58, 141, 94, 157)
    panel(a, 97, 141, 133, 157)
    panel(a, 136, 141, 172, 157, face=CREAM, bevel=GOLD)
    panel(a, 175, 141, 211, 157, face=CREAM, bevel=GOLD)

    im = Image.new("P", (W, H))
    flat = [a[y][x] for y in range(H) for x in range(W)]
    im.putdata(flat)
    im.putpalette([c for rgb in BG_PAL for c in rgb])
    out = os.path.join(GFX, "background", "sPinyinNamingScreenBackground.png")
    im.save(out)
    print("wrote", out)


# ---- 光标精灵 ----
# 纯色内面块: 效果=把选中框的白底染成黄色, 但**右下各留1px**露出框自身的
# 右下斜面线(白键=暖灰 / 米白钮=金), 与未选中框的右下线条连续一致。
# small 11x14@32x32(键/候选), button/long 34x14@64x32(按钮, 内面35px超出32画布,
# button 光标 OAM 已升级 64x32)。画在精灵(1,1)处: 覆盖框内面左上高光区,
# 距描边1px, 右下距斜面线1px。
CURSOR_YELLOW = (230, 222, 90)


def draw_cursor(subdir, png_name, canvas_w, canvas_h, face_w):
    """face_w=框内面宽; 黄块=内面去掉右列/底行(各1px), 即 (face_w-1)x14 @精灵(1,1)。"""
    a = [[0] * canvas_w for _ in range(canvas_h)]
    for y in range(1, 15):            # 14 tall: 内面高15 - 底部斜面行1px
        for x in range(1, 1 + face_w - 1):   # 内面宽 - 右侧斜面列1px
            a[y][x] = 1
    im = Image.new("P", (canvas_w, canvas_h))
    im.putdata([a[y][x] for y in range(canvas_h) for x in range(canvas_w)])
    pal = [(0, 0, 0), CURSOR_YELLOW] + [(255, 255, 255)] * 14
    im.putpalette([c for rgb in pal for c in rgb])
    out = os.path.join(GFX, subdir, png_name)
    im.save(out)
    print("drew", out, f"solid {face_w-1}x14 @(1,1)")


def main():
    gen_background()
    draw_cursor("cursor_small", "sPinyinCursorSmall.png", 32, 32, 12)
    draw_cursor("cursor_button", "sPinyinCursorButton.png", 64, 32, 35)
    draw_cursor("cursor_long_button", "sPinyinCursorLongButton.png", 64, 32, 35)


if __name__ == "__main__":
    main()
