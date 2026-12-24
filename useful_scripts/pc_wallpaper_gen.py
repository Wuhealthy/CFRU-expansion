# -*- coding: utf-8 -*-
"""PC 盒子壁纸替换生成器

把 PC_Wallpapers/ 里的 PNG(160x144, <=15色) 转成 GBA PC 盒子壁纸格式:
  tiles   = 4bpp 去重 tile 集 (<=255个), LZ77 压缩
  tilemap = 20x18 个 u16 标准 BG 表项 (tile号 | 底槽1<<12), LZ77 压缩
  palette = 64 字节 (2 槽 x 16 色, 内容相同 -- 槽1为滚动双缓冲备用)

壁纸结构 = 整张图 20x18 铺满 + 行0-2 的四角 (列0-1/18-19) 置 0000 全透明格:
  透明处透出 BG3 滚动精灵球背景层 (PSS 每帧 ChangeBgX/Y(3,128,..) 斜滚,
  GBA 文屏 BG 像素0 = 透明), 盒子名文字精灵绘制在行0-2 的图内容上。
生成 src/pc_wallpapers.c, 配合 repoints 里对应壁纸槽的三条重定向生效。

原版 sWallpapers 表 @0x083D2A10, 每项 {tiles, tileMap, palettes} 12 字节:
  槽0=FOREST(盒1默认), 槽 N 表项地址 = 0x083D2A10 + N*0xC
用法: python useful_scripts/pc_wallpaper_gen.py
"""
import struct
import os
from PIL import Image

# (PNG 文件名, 符号后缀, 壁纸槽, 显示名)  -- 显示名会生成 CN() 字符串并重指向 PC 文本表
# 分类: 页1陆地风景(0-3) 页2海空风景(4-7) 页3宝可梦(8-11) 页4特别(12-15); 槽0=盒1默认
WALLPAPER_JOBS = [
    ('Grass.png', 'Grass', 0, '草原'),
    ('Crag.png', 'Crag', 1, '岩场'),
    ('Mars.png', 'Mars', 2, '火山'),
    ('Snow.png', 'Snow', 3, '雪原'),
    ('Beach.png', 'Beach', 4, '海滩'),
    ('Sea.png', 'Sea', 5, '大海'),
    ('Sky.png', 'Sky', 6, '天空'),
    ('Space.png', 'Space', 7, '星空'),
    ('Johto Starters.png', 'JohtoStarters', 8, '城都御三家'),
    ('Sinnoh Starters.png', 'SinnohStarters', 9, '神奥御三家'),
    ('Kyurem Black.png', 'KyuremBlack', 10, '暗黑酋雷姆'),
    ('Kyurem White.png', 'KyuremWhite', 11, '焰白酋雷姆'),
    ('Kimono Girl.png', 'KimonoGirl', 12, '和服女孩'),
    ('Musical.png', 'Musical', 13, '音乐会'),
    ('Nostalgia.png', 'Nostalgia', 14, '怀旧'),
    ('Team Rocket.png', 'TeamRocket', 15, '火箭队'),
]

# 分类页显示名(每页4个槽): PC 壁纸选单的 SCENERY1/2/3/ETCETERA
PAGE_NAMES = ['陆地风景', '海空风景', '宝可梦', '特别']

TABLE_BASE = 0x083D2A10  # sWallpapers[0].tiles

# PC 文本表(gPCText)里 SCENERY1..3/ETCETERA 页名与 16 壁纸名的指针存放地址
# (插入区表 = CFRU 实际使用的副本; 原版 ROM 表一并改掉保持一致)
PAGE_NAME_PTRS = {
    'insert': 0x0939AB7C, 'orig': 0x083D3584,
}
WALLPAPER_NAME_PTRS = {
    'insert': 0x0939AB8C, 'orig': 0x083D3594,
}

OUT_C = os.path.join(os.path.dirname(__file__), '..', 'src', 'pc_wallpapers.c')

# 行0-2 的四角透明格 (列0-1 / 18-19): 透出 BG3 滚动精灵球
TRANSPARENT_CORNERS = [(r, c) for r in (0, 1, 2) for c in (0, 1, 18, 19)]


def repoint_addrs(slot):
    base = TABLE_BASE + slot * 0xC
    return (base, base + 4, base + 8)


def bgr555(rgb):
    r, g, b = rgb
    f = lambda v: int(round(v * 31 / 255))
    return f(r) | (f(g) << 5) | (f(b) << 10)


def lz77(data):
    """GBA BIOS LZ77 压缩 (贪心最长匹配, 窗口4096, 长度3..18)"""
    out = bytearray(b'\x10')
    out += len(data).to_bytes(3, 'little')
    pos_table = {}
    MIN_LEN, MAX_LEN, WINDOW = 3, 18, 4096
    i = 0
    n = len(data)
    while i < n:
        block_ctrl = 0
        block_items = bytearray()
        for bit in range(7, -1, -1):
            if i >= n:
                break
            best_len, best_pos = 0, 0
            if i + MIN_LEN <= n:
                key = data[i:i + MIN_LEN]
                for p in reversed(pos_table.get(key, ())):
                    disp = i - p
                    if disp > WINDOW:
                        break
                    ln = MIN_LEN
                    while ln < MAX_LEN and i + ln < n and data[p + ln] == data[i + ln]:
                        ln += 1
                    if ln > best_len:
                        best_len, best_pos = ln, p
                        if ln == MAX_LEN:
                            break
            if best_len >= MIN_LEN:
                block_ctrl |= (1 << bit)
                disp = i - best_pos
                block_items += bytes([((best_len - MIN_LEN) << 4) | ((disp - 1) >> 8), (disp - 1) & 0xFF])
                for k in range(best_len):
                    if i + k + MIN_LEN <= n:
                        pos_table.setdefault(data[i + k:i + k + MIN_LEN], []).append(i + k)
                i += best_len
            else:
                block_items.append(data[i])
                if i + MIN_LEN <= n:
                    pos_table.setdefault(data[i:i + MIN_LEN], []).append(i)
                i += 1
        out.append(block_ctrl)
        out += block_items
    return bytes(out)


def unlz(buf):
    """解压校验用 (buf 从 LZ 头开始)"""
    assert buf[0] == 0x10
    size = int.from_bytes(buf[1:4], 'little')
    out = bytearray()
    i = 4
    while len(out) < size:
        ctrl = buf[i]; i += 1
        for bit in range(7, -1, -1):
            if len(out) >= size:
                break
            if ctrl & (1 << bit):
                b1, b2 = buf[i], buf[i + 1]; i += 2
                ln = ((b1 >> 4) & 0xF) + 3
                disp = ((b1 & 0xF) << 8 | b2) + 1
                for _ in range(ln):
                    out.append(out[-disp])
            else:
                out.append(buf[i]); i += 1
    return bytes(out)


def merge_tiles(tile_keys, budget):
    """超过 budget 个唯一tile时, 低频tile向像素差最小的已接受tile归并"""
    from collections import Counter
    freq = Counter(tile_keys)
    for max_diff in (4, 6, 8, 10, 12, 16, 24, 32, 64, 64):
        accepted = []
        alias = {}
        overflow = False
        for key, _cnt in sorted(freq.items(), key=lambda kv: -kv[1]):
            if key in alias:
                continue
            if len(accepted) < budget:
                alias[key] = len(accepted)
                accepted.append(key)
                continue
            best, best_d = None, 999
            for akey in accepted:
                d = sum(1 for a, b in zip(key, akey) if a != b)
                if d < best_d:
                    best, best_d = akey, d
            if best_d <= max_diff:
                alias[key] = alias[best]
            else:
                overflow = True
                break
        if not overflow:
            return alias, accepted, max_diff
    raise AssertionError('tile归并失败')


def convert(png_path, suffix, name):
    im = Image.open(png_path).convert('RGB')
    w, h = im.size
    assert (w, h) == (160, 144), '%s 尺寸必须为160x144, 当前%dx%d' % (png_path, w, h)

    # 收集颜色(首次出现顺序)+频率; 近白色(白底) -> 调色板号0 = 透明(透出 BG3 滚动精灵球)
    colors = []
    freqs = {}
    for y in range(h):
        for x in range(w):
            c = im.getpixel((x, y))
            if c not in colors:
                colors.append(c)
            freqs[c] = freqs.get(c, 0) + 1
    white_set = {c for c in colors if min(c) >= 235}
    for c in white_set:
        del freqs[c]
    colors = [c for c in colors if c not in white_set]
    assert len(colors) <= 15, '%s 颜色数%d超过15' % (png_path, len(colors))
    color_id = {c: i + 1 for i, c in enumerate(colors)}

    # 收集全部 tile 像素串 (按位置顺序, 行0-2四角不参与但位置保留)
    tile_pixels = []
    for ty in range(18):
        for tx in range(20):
            tile_pixels.append(bytes(
                color_id.get(im.getpixel((tx * 8 + px_, ty * 8 + py)), 0)
                for py in range(8) for px_ in range(8)))

    unique = set(tile_pixels)
    merged_info = ''
    if len(unique) > 255:
        alias, accepted, max_diff = merge_tiles(tile_pixels, 255)
        merged_info = ' (相似tile归并%d->%d, 容差%d像素)' % (len(unique), len(accepted), max_diff)
    else:
        accepted, seen, alias = [], set(), {}
        for k in tile_pixels:
            if k not in seen:
                seen.add(k)
                accepted.append(k)
            alias[k] = accepted.index(k)

    # 编号: tile0 = 全零透明tile (行0-2四角0000表项专用); 内容tile按 accepted 顺序连续编号 1..N
    final_ids = {}
    next_id = 1
    for k in accepted:
        if any(k):
            final_ids[k] = next_id
            next_id += 1
        else:
            final_ids[k] = 0
    content = [k for k in accepted if any(k)]

    # tileset 4bpp: tile0 空白在前 + 内容tile
    raw_tiles = bytearray(32)
    for k in content:
        raw_tiles += bytes(k[i] | (k[i + 1] << 4) for i in range(0, 64, 2))
    n_tiles = 1 + len(content)
    assert n_tiles <= 255, '%s tile总数%d超过255' % (png_path, n_tiles)

    # tilemap: u16 表项 = tile号 | 底槽1<<12; 行0-2四角 = 0000 全透明 (透出 BG3 滚动精灵球)
    tilemap = bytearray()
    for ty in range(18):
        for tx in range(20):
            if (ty, tx) in TRANSPARENT_CORNERS:
                e = 0x0000
            else:
                e = final_ids[accepted[alias[tile_pixels[ty * 20 + tx]]]] | 0x1000
            tilemap += bytes([e & 0xFF, e >> 8])

    # 调色板: 两个槽内容相同; 槽内0 = 透明, palette[0] 值记为白(像素0即透明, 值无意义)
    pal = [0x0000] * 16
    pal[0] = bgr555((255, 255, 255))
    for c, i in color_id.items():
        pal[i] = bgr555(c)
    palettes = pal + pal

    lz_tiles = lz77(bytes(raw_tiles))
    lz_tilemap = lz77(bytes(tilemap))
    assert bytes(unlz(lz_tiles)) == bytes(raw_tiles)
    assert bytes(unlz(lz_tilemap)) == bytes(tilemap)

    print('%s: %d色, %d tile%s (压缩后 tiles %dB / tilemap %dB)' % (
        png_path, len(colors), n_tiles, merged_info, len(lz_tiles), len(lz_tilemap)))

    return {
        'suffix': suffix,
        'name': name,
        'tiles': lz_tiles,
        'tilemap': lz_tilemap,
        'palettes': palettes,
    }


def emit_c(results):
    lines = [
        '// PC 盒子壁纸 (由 useful_scripts/pc_wallpaper_gen.py 从 PC_Wallpapers/ 生成, 勿手改)',
        '// 格式: {LZ77 tiles, LZ77 20x18 tilemap, 64字节调色板}, 配合 repoints 重定向 sWallpapers 表项',
        '#include "defines.h"',
        '',
    ]
    for r in results:
        sfx = r['suffix']
        lines.append('// tiles LZ77 (%d bytes)' % len(r['tiles']))
        lines.append('const u8 ALIGNED(4) sWallpaper%sTiles[] = {' % sfx)
        for i in range(0, len(r['tiles']), 12):
            lines.append('    ' + ', '.join('0x%02X' % b for b in r['tiles'][i:i + 12]) + ',')
        lines.append('};')
        lines.append('')
        lines.append('// tilemap LZ77, 20x18=360个u16表项 (%d bytes)' % len(r['tilemap']))
        lines.append('const u8 ALIGNED(4) sWallpaper%sTilemap[] = {' % sfx)
        for i in range(0, len(r['tilemap']), 16):
            lines.append('    ' + ', '.join('0x%02X' % b for b in r['tilemap'][i:i + 16]) + ',')
        lines.append('};')
        lines.append('')
        lines.append('// 调色板 2槽x16色')
        lines.append('const u16 ALIGNED(4) sWallpaper%sPalettes[32] = {' % sfx)
        for i in range(0, 32, 8):
            lines.append('    ' + ', '.join('0x%04X' % c for c in r['palettes'][i:i + 8]) + ',')
        lines.append('};')
        lines.append('')

    # 显示名(gPCText 重指向用)
    lines.append('// ===== 显示名 =====')
    for i, name in enumerate(PAGE_NAMES):
        lines.append('const u8 ALIGNED(4) sPCPageName%d[] = CN("%s");' % (i + 1, name))
    lines.append('')
    for r in results:
        lines.append('const u8 ALIGNED(4) sPCWallpaperName%d[] = CN("%s");' % (r['slot'], r['name']))
    lines.append('')

    with open(OUT_C, 'w', encoding='utf-8', newline='') as f:
        f.write('\n'.join(lines))
    print('生成', os.path.normpath(OUT_C))


def print_repoints(results):
    print('')
    print('# PC 盒子壁纸替换 (pc_wallpaper_gen.py 生成)')
    for r in results:
        t, m, p = repoint_addrs(r['slot'])
        print('sWallpaper%sTiles %08X' % (r['suffix'], t))
        print('sWallpaper%sTilemap %08X' % (r['suffix'], m))
        print('sWallpaper%sPalettes %08X' % (r['suffix'], p))
    print('# 显示名重指向 (gPCText 两份指针表)')
    for i in range(len(PAGE_NAMES)):
        for tag, base in PAGE_NAME_PTRS.items():
            print('sPCPageName%d %08X' % (i + 1, base + i * 4))
    for r in results:
        for tag, base in WALLPAPER_NAME_PTRS.items():
            print('sPCWallpaperName%d %08X' % (r['slot'], base + r['slot'] * 4))


def main():
    base = os.path.join(os.path.dirname(__file__), '..', 'PC_Wallpapers')
    results = []
    for png, suffix, slot, name in WALLPAPER_JOBS:
        r = convert(os.path.join(base, png), suffix, name)
        r['slot'] = slot
        results.append(r)
    results.sort(key=lambda r: r['slot'])
    emit_c(results)
    print_repoints(results)


if __name__ == '__main__':
    main()
