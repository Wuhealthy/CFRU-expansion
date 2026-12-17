# -*- coding: utf-8 -*-
"""生成战斗 L 键信息屏提示按钮「Pinyin / NewBag 浅色风格」精灵 TeamPreviewTrigger.png。

用法:
    python -I useful_scripts/info_hint_gen.py

产出:
    graphics/Battle_UI/Team_Preview/Sprites/TeamPreviewTrigger.png  (32x32 4bpp <=16色)

风格严格对齐 sPinyinNamingScreenBackground + NB_BG:
 - 奶油主体面 #F6EEC5(不用纯白) / 1px 墨色描边 #393939 / 深蓝强调块 #5A82C8
 - 外圈保留 1px 白边(深色战斗背景上勾出轮廓), 其内 1px 墨色描边(角部切角圆角)
 - 顶部深蓝 L 徽标(墨框蓝底白字母, 同 pinyin 顶部横带/NB_BG 图标块)
 - 「对战/信息」沿用原版的 9x9 游戏字形核心像素(索引1), 重着色为墨色扁平无阴影
用法见 src/battle_indicators.c sInfoHintSpriteSheet (32x32 OBJ, 从屏幕左缘滑出)。
"""
import io
import os
import subprocess
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "graphics", "Battle_UI", "Team_Preview", "Sprites", "TeamPreviewTrigger.png")
OUT = SRC
PREVIEW = r"C:\Users\HG006790\AppData\Local\Temp\info_hint_preview.png"

# ---- 调色板 (索引 0 = OBJ 透明) ----
PAL = [
    (0, 164, 255),    # 0 透明(沿用旧图关键色, OBJ 像素值 0 恒透明)
    (255, 255, 255),  # 1 白(L 字母 / 外圈白边)
    (57, 57, 57),     # 2 墨 #393939(描边 + 对战信息文字)
    (90, 130, 200),   # 3 深蓝 #5A82C8(L 徽标底)
    (246, 238, 197),  # 4 奶油 #F6EEC5(主体面, 同图鉴导航数值块; 不用纯白)
]
TRANS, WHITE, INK, BLUE, CREAM = range(5)

W = H = 32


def load_original_image():
    """读取 git HEAD 里的原版暗色按钮做提取源; 不读工作区文件(它会被本脚本覆盖)。"""
    rel = os.path.relpath(SRC, ROOT).replace("\\", "/")
    data = subprocess.run(["git", "-C", ROOT, "show", f"HEAD:{rel}"],
                          capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(data))


def load_old_text_cores():
    """原版「对战/信息」字形核心(索引1白笔画)按行提取, 舍弃阴影与徽标区。"""
    px = load_original_image().load()
    cores = set()
    for y in range(9, 29):
        for x in range(1, 31):
            if px[x, y] == 1:
                cores.add((x, y))
    return cores


def gen_sprite():
    cores = load_old_text_cores()
    a = [[TRANS] * W for _ in range(H)]

    # 1) 外圈 1px 白边: 只包上/下/右三边(左缘从屏幕边滑出, 同原版无边), 角部切角
    for x in range(0, W - 1):
        a[0][x] = a[H - 1][x] = WHITE
    for y in range(1, H - 1):
        a[y][W - 1] = WHITE
    # 2) 1px 墨色描边: 同样只包上/下/右, 顶/底墨行延伸到 x0(同原版左缘轮廓 白/墨/面/墨/白)
    for x in range(0, W - 2):
        a[1][x] = a[H - 2][x] = INK
    for y in range(2, H - 2):
        a[y][W - 2] = INK
    for cx, cy in ((W - 2, 1), (W - 2, H - 2)):
        a[cy][cx] = WHITE
    # 3) 主体奶油面 #F6EEC5 (不用纯白, 同图鉴导航数值块); 左缘 x0..1 直通面板色
    for y in range(2, H - 2):
        for x in range(0, W - 2):
            a[y][x] = CREAM

    # 4) 顶部 L 徽标: 墨框 + 深蓝底(行2..10, 列11..20, 角部切角露奶油面)
    bx0, by0, bx1, by1 = 11, 2, 20, 10
    for x in range(bx0 + 1, bx1):
        a[by0][x] = a[by1][x] = INK
    for y in range(by0 + 1, by1):
        a[y][bx0] = a[y][bx1] = INK
    a[by0][bx0] = a[by0][bx1] = CREAM  # 角切露奶油面
    a[by1][bx0] = a[by1][bx1] = CREAM
    for y in range(by0 + 1, by1):
        for x in range(bx0 + 1, bx1):
            a[y][x] = BLUE
    # 白色 L 字母: 竖笔 2px 宽(列14..15, 行4..8) + 底横笔(列14..17, 行8)
    for y in range(4, 9):
        a[y][14] = a[y][15] = WHITE
    for x in range(14, 18):
        a[8][x] = WHITE

    # 5) 「对战/信息」墨色文字: 旧字形核心整体下移 1px(顶部让位给徽标)
    for x, y in cores:
        a[y + 1][x] = INK

    im = Image.new("P", (W, H))
    im.putdata([a[y][x] for y in range(H) for x in range(W)])
    im.putpalette([c for rgb in PAL for c in rgb] + [255, 255, 255] * (16 - len(PAL)) * 1)
    im.save(OUT)
    print("wrote", OUT)

    # 预览: 深色战斗背景底 + 3x 放大 (新旧对比)
    old_im = load_original_image().convert("RGB")
    bg = Image.new("RGB", ((W * 3 + 8) * 2, H * 3 + 8), (72, 96, 72))
    bg.paste(old_im.resize((W * 3, H * 3), Image.NEAREST), (4, 4))
    bg.paste(im.convert("RGB").resize((W * 3, H * 3), Image.NEAREST), (W * 3 + 12, 4))
    bg.save(PREVIEW)
    print("preview", PREVIEW)


if __name__ == "__main__":
    gen_sprite()
