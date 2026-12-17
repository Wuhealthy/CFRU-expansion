# -*- coding: utf-8 -*-
"""生成战斗特性弹窗「Pinyin / NewBag 浅色风格」贴图 Ability_Pop_Up.png。

用法:
    python -I useful_scripts/ability_popup_gen.py

产出:
    graphics/Attack_Particles/Uncompressed/Ability_Pop_Up.png  (64x64 4bpp 16色)

风格对齐 sPinyinNamingScreenBackground + NB_BG: 白面板 + 墨色描边 + 深蓝分隔线。
结构不变(上/下两个盒子 + 运行时文字打印区), 仅调色板语义化重映射:

代码依赖(src/ability_battle_effects.c), 索引含义必须保持:
 - 打印文字用色板 {1, 5, 0}: idx1 = 两行文本的窗口底填充(整块内面),
   idx5 = 文字颜色, idx0 = 阴影(透明)
 - sOverwrittenPixelsTable 在打印后把左缘像素与 13/14 行(下半盒 45..47 行)
   从本图恢复 → 分隔线颜色必须画在图的 13/14 行上
 - spriteId2 用 +32 tile 显示下半 32..63 行的小盒(对手侧镜像盒)

调色板映射: 1/6/7→白 #FFFFFF(下主体/特性行内面), 2/3/4→墨 #393939(描边),
5→墨 #393939(特性行文字色+左缘恢复), 8→深蓝 #5A82C8(上主体/宝可梦名行),
0 透明键不变。上下分蓝白主色, 中间线为蓝白交界的自然分界(行13/14 恢复为白)。
像素修正: 行3..12 与下半 35..44 行的旧底色带(原 idx5)改深蓝, 与运行时
上条「蓝底白字」填充一致; C 侧 PrintBattlerOnAbilityPopUp 色板同步改为 {8,1,0}。
"""
import io
import os
import subprocess
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "graphics", "Attack_Particles", "Uncompressed", "Ability_Pop_Up.png")
OUT = SRC
PREVIEW = r"C:\Users\HG006790\AppData\Local\Temp\ability_popup_preview.png"

# 新调色板: 索引位置不变(代码按索引取色), 仅换色
NEW_PAL = [
    (1, 0x39, 0x39),  # 占位, 下面按索引写
]
PALETTE = {
    0: (0x01, 0xB1, 0x5B),  # 透明键(不变, grit 约定)
    1: (255, 255, 255),     # 窗口底填充 → 白
    2: (57, 57, 57),        # 描边 → 墨 #393939
    3: (57, 57, 57),        # 左缘恢复色 → 墨
    4: (57, 57, 57),        # 底描边 → 墨
    5: (57, 57, 57),        # 文字色/左缘恢复色 → 墨
    6: (255, 255, 255),     # 过渡行 → 白
    7: (255, 255, 255),     # 面板面 → 白
    8: (90, 130, 200),      # 分隔线恢复行 → 深蓝 #5A82C8
}


def load_original():
    """读 git HEAD 原图做转换源; 不读工作区文件(会被本脚本覆盖)。"""
    rel = os.path.relpath(SRC, ROOT).replace("\\", "/")
    data = subprocess.run(["git", "-C", ROOT, "show", f"HEAD:{rel}"],
                          capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(data))


def gen():
    im = load_original().copy()
    px = im.load()

    # 1) 调色板语义化重映射
    pal = im.getpalette()
    for idx, rgb in PALETTE.items():
        pal[idx * 3], pal[idx * 3 + 1], pal[idx * 3 + 2] = rgb
    im.putpalette(pal)

    # 2) 上主体(宝可梦名行)改蓝: 上盒行3..13 x2..63 → 深蓝 (蓝带/白条各 11 行)
    #    关键: 打印填充只覆盖 行5..7 的 x0..23 与 行8..15 的 x0..63,
    #    其余像素直接显示本图, 露出的区域必须与填充同色; 行14/15 由恢复表还原为白
    for y in range(3, 14):
        for x in range(2, 64):
            px[x, y] = 8
    # 3) 白条行14..24 → 白
    for y in range(14, 25):
        for x in range(2, 64):
            px[x, y] = 1
    # 4) 下半盒(git HEAD 已是用户重设计的小白盒 x0..26, 左侧接上盒右侧):
    #    行35..45 面区(x0..23) 画深蓝带 (11 行), 行46..56 白条 (11 行); 墨框 x24..26 保留
    for y in range(35, 46):
        for x in range(0, 24):
            px[x, y] = 8

    im.save(OUT)
    print("wrote", OUT)
    return im


def preview(im):
    """预览: 模拟运行时效果(白底 + 墨字) 3x 放大。"""
    sim = im.copy().convert("RGB")
    draw = ImageDraw.Draw(sim)
    try:
        f = ImageFont.truetype(r"C:\Windows\Fonts\simsun.ttc", 11)
    except Exception:
        f = None
    draw.text((7, 4), "皮卡丘的", fill=(57, 57, 57), font=f)
    draw.text((7, 16), "静电", fill=(57, 57, 57), font=f)
    sim.resize((W * 3, H * 3) if False else (192, 192), Image.NEAREST).save(PREVIEW)
    print("preview", PREVIEW)


W = H = 64

if __name__ == "__main__":
    preview(gen())
