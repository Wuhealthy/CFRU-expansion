# -*- coding: utf-8 -*-
"""生成任务界面「Pinyin / NewBag 浅蓝白面板风格」背景 Menu_BG.png。

用法:
    python -I useful_scripts/quest_bg_gen.py

产出:
    graphics/QuestMenu/Menu_BG.png  (256x160 4bpp <=16色, 可见区 240x160)

风格严格对齐 sPinyinNamingScreenBackground + NB_BG:
 - 天蓝底色 #6A9CD5 / 纯白圆角面板 #FFFFFF / 1px 墨色描边 #393939
 - 顶部深蓝横带 #5A82C8 (y=0..15, 同 Pinyin 命名画面顶栏)
 - 中部左右分栏白面板 (任务名 x=3..189 + 状态 x=192..236, y=18..83),
   内部 3 条 1px #5A82C8 分隔线 (y=34/50/66, 16px 行距, 同 NB_BG 列表线)
 - 底部白详情卡片 (x=3..236, y=96..158):
   顶部奶油强调条 #F6EEC5 (y=98..112, 地点栏) + 1px #5A82C8 分隔线 (y=114),
   左下深蓝图标框 #5A82C8 (外框 x=7..40, y=119..152; 内面 32x32, 同 NB_BG),
   右侧纯白说明区 (x=45..234, y=116..156)
与 src/quest_menu.c 的窗口及精灵坐标逐像素对齐, 勿随意改动坐标。
"""
import os
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "graphics", "QuestMenu", "Menu_BG.png")

# ---- 调色板 (<=16 项, 索引 0 为 GBA 背景底色) ----
BG_PAL = [
    (106, 156, 213),  # 0 BLUE  #6A9CD5 天蓝底色 (backdrop/field)
    (255, 255, 255),  # 1 WHITE #FFFFFF 白色面板面
    (57, 57, 57),     # 2 INK   #393939 墨色描边 (1px 外框)
    (90, 130, 200),   # 3 BAND  #5A82C8 深蓝 (顶栏 / 行分隔线 / 图标框底色)
    (246, 238, 197),  # 4 CREAM #F6EEC5 奶油强调条 (地点栏底色)
]
BLUE, WHITE, INK, BAND, CREAM = range(5)
BG_PAL = BG_PAL + [(255, 255, 255)] * (16 - len(BG_PAL))

W, H = 256, 160


def hline(a, y, x0, x1, c):
    for x in range(x0, x1 + 1):
        a[y][x] = c


def vline(a, x, y0, y1, c):
    for y in range(y0, y1 + 1):
        a[y][x] = c


def fill_rect(a, x0, y0, x1, y1, c):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            a[y][x] = c


def rounded_panel(a, x0, y0, x1, y1, face=WHITE):
    """NB_BG 风格圆角白面板: 1px 墨色描边 + 四角 1px 切角露蓝底 + 纯白内面。"""
    hline(a, y0, x0 + 1, x1 - 1, INK)
    hline(a, y1, x0 + 1, x1 - 1, INK)
    vline(a, x0, y0 + 1, y1 - 1, INK)
    vline(a, x1, y0 + 1, y1 - 1, INK)
    fill_rect(a, x0 + 1, y0 + 1, x1 - 1, y1 - 1, face)


def gen_background():
    a = [[BLUE] * W for _ in range(H)]

    # 1) 顶部深蓝横带: y=0..15, x=0..239 (同 sPinyinNamingScreenBackground)
    fill_rect(a, 0, 0, 239, 15, BAND)

    # 2) 中部任务列表双面板: y=18..83 (上留 2px 蓝底, 下留 12px 蓝底给下翻箭头 y=90)
    #    左栏: 任务名称 (x=3..189, 内面 4..188); 2px 间隔 (190..191); 右栏: 状态 (x=192..236, 内面 193..235)
    rounded_panel(a, 3, 18, 189, 83)
    rounded_panel(a, 192, 18, 236, 83)

    # 4 行 x 16px 步长 (WIN_LIST top=16, upText_Y=4 -> 文字起于 y=20/36/52/68)
    # 3 条 1px 深蓝分隔线 y=34/50/66, 左右距面板内壁各缩 1px (同 NB_BG)
    for dy in (34, 50, 66):
        hline(a, dy, 5, 187, BAND)
        hline(a, dy, 194, 234, BAND)

    # 3) 底部详情卡片: x=3..236, y=96..158 (左右与上方双面板对齐, 底留 1px 蓝底)
    rounded_panel(a, 3, 96, 236, 158)

    # 地点强调条 (y=98..112, 左右/顶各缩 1px 白边, 同 NB_BG 左侧奶油顶条) + y=114 深蓝分隔线
    fill_rect(a, 5, 98, 234, 112, CREAM)
    hline(a, 114, 5, 234, BAND)

    # 左下图标框: 1px 墨色直角框 x=7..40, y=119..152; 内部 32x32 深蓝填充 (同 NB_BG)
    hline(a, 119, 7, 40, INK)
    hline(a, 152, 7, 40, INK)
    vline(a, 7, 119, 152, INK)
    vline(a, 40, 119, 152, INK)
    fill_rect(a, 8, 120, 39, 151, BAND)

    im = Image.new("P", (W, H))
    im.putdata([a[y][x] for y in range(H) for x in range(W)])
    im.putpalette([c for rgb in BG_PAL for c in rgb])
    im.save(OUT)
    print("wrote", OUT)


if __name__ == "__main__":
    gen_background()
