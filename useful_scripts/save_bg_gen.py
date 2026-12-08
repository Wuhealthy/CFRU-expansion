# -*- coding: utf-8 -*-
"""生成保存画面「BW/新背包浅色风格」背景 saveScreenBg.png。

用法:
    python -I useful_scripts/save_bg_gen.py

产出:
    graphics/Save_Screen/saveScreenBg.png  (240x160 4bpp 16色)

风格参照 NewBag NB_BG / 拼音命名画面 (蓝底 #6A9CD5 / 白面板 / 墨色描边 #393939 /
蓝强调 #5A82C8 / 奶油高亮 #F6EEC5)。线条结构与原版深色 saveScreenBg 逐行对齐:
 - 上半部整框 y3..105 (2px 圆角外框), 内部三段由强调线分隔:
   顶部面板 y6..39 / 图标条带 y42..69 / 中部条带 y72..103
 - 底部框 y116..157 (更宽 x2..237, 1px 边框 + 顶部淡蓝强调线 + 底部蓝强调线)
 - 页点 4x4 @ tile 行13 y107..110, 列 8..21, 高亮 tile 在列 14
 - 软盘图标体色固定用 0 号调色板槽 9 (FLOPPY_PAL_INDEX, 运行时闪烁改色)
颜色映射: #585858外框/#A8A8A8→墨 #393939, #787878强调线→蓝 #5A82C8,
#C8C8C8边线/#D8D8D8→淡蓝 #D8E4F4, #383838/#F0F0F0填充→白, #5048B8子弹→蓝。

窗口矩形 (save_screen.c, 像素值0=透明, 仅字形覆盖图像):
 WIN_DATE (16,8)-(223,23)  WIN_PLACE (16,24)-(223,39)  WIN_STATS (16,72)-(223,87)
 WIN_TIME (16,88)-(175,103)  WIN_YESNO (184,88)-(231,119)  WIN_BOX (16,120)-(223,143)
"""
import os
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "graphics", "Save_Screen", "saveScreenBg.png")
PREVIEW = r"C:\Users\HG006790\AppData\Local\Temp\ss_view\new_design.png"

# ---- 调色板(<=16 项; 槽 9 = 软盘体色, 与 save_screen.c FLOPPY_PAL_INDEX 对齐) ----
BG_PAL = [
    (106, 156, 213),  # 0 蓝底(场地)
    (255, 255, 255),  # 1 白(面板面)
    (57, 57, 57),     # 2 墨色(外框描边/软盘轮廓)
    (90, 130, 200),   # 3 深蓝(强调线/子弹/分隔线)
    (246, 238, 197),  # 4 奶油(备用)
    (189, 164, 32),   # 5 金(页点高亮)
    (127, 168, 222),  # 6 天蓝(备用)
    (216, 228, 244),  # 7 淡蓝(条带边线/框顶强调线, 对应原版 #C8C8C8/#D8D8D8)
    (255, 255, 255),  # 8 白(备用)
    (127, 168, 222),  # 9 天蓝(软盘体色初值=亮态)
]
FIELD, WHITE, INK, BLUE, CREAM, GOLD, SKY, PALE = range(8)
BG_PAL = BG_PAL + [(255, 255, 255)] * (16 - len(BG_PAL))

W, H = 240, 160


def hline(a, y, x0, x1, c):
    for x in range(x0, x1 + 1):
        a[y][x] = c


def vline(a, x, y0, y1, c):
    for y in range(y0, y1 + 1):
        a[y][x] = c


def gen_background():
    a = [[FIELD] * W for _ in range(H)]

    # ============ 上半部整框 y3..105 (2px 圆角外框, 内部三段) ============
    # 外框: 顶 y3(内缩1px圆角)/y4, 底 y104/y105(内缩1px圆角), 侧柱 x4..5 / x234..235
    hline(a, 3, 5, 234, INK)
    hline(a, 4, 4, 235, INK)
    hline(a, 104, 4, 235, INK)
    hline(a, 105, 5, 234, INK)
    vline(a, 4, 4, 104, INK)
    vline(a, 5, 4, 104, INK)
    vline(a, 234, 4, 104, INK)
    vline(a, 235, 4, 104, INK)

    # 顶部面板 (日期/地点): 顶强调线(内缩) + 白填充 + 底强调线
    hline(a, 5, 7, 232, BLUE)
    for y in range(6, 40):
        for x in range(6, 234):
            a[y][x] = WHITE
    hline(a, 40, 6, 233, BLUE)

    # 图标条带 y42..69: 淡蓝边线 y41/y70 + 白填充
    hline(a, 41, 6, 233, PALE)
    for y in range(42, 70):
        for x in range(6, 234):
            a[y][x] = WHITE
    hline(a, 70, 6, 233, PALE)

    # 中部条带 (徽章/图鉴/游玩时间): 顶强调线 + 白填充
    hline(a, 71, 6, 233, BLUE)
    for y in range(72, 104):
        for x in range(6, 234):
            a[y][x] = WHITE

    # ============ 页点带 (两框之间的场地上, 同原版) ============
    # 普通页点 4x4 白色, tile 起始+2px (x=col*8+2, y107..110); 高亮 tile 列14 = 金色
    for c in range(8, 22):
        x = c * 8 + 2
        color = GOLD if c == 14 else WHITE
        for dy in range(4):
            for dx in range(4):
                a[107 + dy][x + dx] = color

    # ============ 底部框 y116..157 (1px 边框, 更宽 x2..237) ============
    hline(a, 116, 3, 236, INK)
    hline(a, 157, 3, 236, INK)
    vline(a, 2, 117, 156, INK)
    vline(a, 237, 117, 156, INK)
    hline(a, 117, 3, 236, PALE)  # 顶部淡蓝强调线 (对应原版 #D8D8D8)
    for y in range(118, 156):
        for x in range(3, 237):
            a[y][x] = WHITE
    hline(a, 156, 3, 236, BLUE)  # 底部蓝强调线 (对应原版 #787878)

    # ============ 行首子弹点 3x3 蓝色 (窗口左侧留白, 坐标同原版) ============
    for by in (15, 31, 79, 95):
        for dy in range(3):
            for dx in range(3):
                a[by + dy][10 + dx] = BLUE

    # ============ 软盘图标 12x12 @ (219..230, 126..137), 同原版位置 ============
    fx, fy = 219, 126
    for y in range(fy, fy + 12):
        for x in range(fx, fx + 12):
            a[y][x] = 9  # 体色槽 9
    hline(a, fy, fx, fx + 11, INK)
    hline(a, fy + 11, fx, fx + 11, INK)
    vline(a, fx, fy, fy + 11, INK)
    vline(a, fx + 11, fy, fy + 11, INK)
    # 快门窗(白) + 滑块(墨)
    for y in range(fy + 1, fy + 4):
        for x in range(fx + 3, fx + 9):
            a[y][x] = WHITE
    for y in range(fy + 1, fy + 4):
        for x in range(fx + 6, fx + 8):
            a[y][x] = INK
    # 标签(白)
    for y in range(fy + 6, fy + 11):
        for x in range(fx + 2, fx + 10):
            a[y][x] = WHITE

    im = Image.new("P", (W, H))
    im.putdata([a[y][x] for y in range(H) for x in range(W)])
    im.putpalette([c for rgb in BG_PAL for c in rgb])
    im.save(OUT)
    print("wrote", OUT)

    # 预览图: 2x 放大 + 半透明标出窗口矩形, 仅供人工核对, 不入仓库
    prev = im.convert("RGB").resize((W * 2, H * 2), Image.NEAREST)
    px = prev.load()
    wins = [(16, 8, 223, 23), (16, 24, 223, 39), (16, 72, 223, 87),
            (16, 88, 175, 103), (184, 88, 231, 119), (16, 120, 223, 143)]
    for wx0, wy0, wx1, wy1 in wins:
        for x in range(wx0 * 2, (wx1 + 1) * 2):
            c = px[x, wy0 * 2]
            px[x, wy0 * 2] = ((c[0] + 255) // 2, c[1], (c[2] + 255) // 2)
            c = px[x, (wy1 + 1) * 2 - 1]
            px[x, (wy1 + 1) * 2 - 1] = ((c[0] + 255) // 2, c[1], (c[2] + 255) // 2)
        for y in range(wy0 * 2, (wy1 + 1) * 2):
            c = px[wx0 * 2, y]
            px[wx0 * 2, y] = ((c[0] + 255) // 2, c[1], (c[2] + 255) // 2)
            c = px[(wx1 + 1) * 2 - 1, y]
            px[(wx1 + 1) * 2 - 1, y] = ((c[0] + 255) // 2, c[1], (c[2] + 255) // 2)
    prev.save(PREVIEW)
    print("preview", PREVIEW)


if __name__ == "__main__":
    gen_background()
