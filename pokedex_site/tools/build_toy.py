#!/usr/bin/env python3
"""打包图鉴站为 bilibili Toy 上传包 (toy_upload.zip)。

Toy 平台约束 (官方 content-checklist.md):
  - 页面运行在 /toy/<slug>/ 子路径下 → 所有资源必须相对路径, 根绝对路径会白屏
  - 入口 index.html 解压后 >1MB → 拒收 (错误码 307000)
  - hash 路由 (#/...) 是推荐做法, 本站正是 hash 路由
  - 产物带内容版本参数 (?v=hash) 利于平台跨版本复用资源

本脚本做的事:
  1. 收集站点文件 (排除 sw.js/tools/README — Toy 下不注册 SW, 与 GH Pages 通道无关)
  2. 给 index.html 的 style.css/app.js/data.js/pwa.js 注入 ?v=<sha1[:8]> 版本参数
     (与 deploy_pages.ps1 同逻辑)
  3. 预检: 入口体积 / 根绝对路径扫描, ERROR 直接失败退出
  4. 打包 zip (forward-slash 条目名, UTF-8 文件名)

用法: python build_toy.py  (在 pokedex_site 目录或任意位置运行, 路径相对脚本定位)
产物: 工程根 pokedex_site_toy_upload.zip (与 pokedex_site/ 同级)
"""

import hashlib
import re
import sys
import zipfile
from pathlib import Path

SITE = Path(__file__).resolve().parent.parent
OUT = SITE.parent / "pokedex_site_toy_upload.zip"  # 输出到站点文件夹外: 站点目录保持干净 (zip 不能留在里面, 否则整个文件夹 >50MB 没法直接上传)

# 与 deploy_pages.ps1 的镜像清单一致, 另排除 sw.js (Toy 下 pwa.js 不注册 SW)
ROOT_FILES = ["index.html", "style.css", "app.js", "pwa.js", "emu.html", "manifest.webmanifest"]
DIRS = ["icons", "data", "sprites", "yogba"]

MAX_INDEX_HTML = 1024 * 1024  # 官方硬上限: 入口 index.html 解压后 1MB (错误码 307000)

# 版本注入目标 (与 deploy_pages.ps1 相同的四个引用)
VERSIONED = ["style.css", "app.js", "data/data.js", "pwa.js"]

# 根绝对路径引用扫描 (排除 "//" 协议相对与 "#..." hash); 命中即 ERROR
ABS_PATH_PATTERNS = [
    r"""\b(?:src|href|action|poster)\s*=\s*["']/(?!/|#)""",
    r"""fetch\(\s*["']/(?!/|#)""",
    r"""import\(\s*["']/(?!/|#)""",
    r"""new\s+URL\(\s*["']/(?!/|#)""",
    r"""location\.(?:href|assign|replace)\s*(?:=\s*["']|\(\s*["'])/(?!/|#)""",
    r"""url\(\s*["']?/(?!/|#)""",  # CSS
]
TEXT_EXTS = {".html", ".js", ".css", ".json", ".webmanifest", ".map", ".d.ts"}


def collect_files():
    files = []
    for name in ROOT_FILES:
        p = SITE / name
        if not p.is_file():
            sys.exit(f"ERROR: 缺少站点文件 {name}")
        files.append(p)
    for d in DIRS:
        base = SITE / d
        if not base.is_dir():
            sys.exit(f"ERROR: 缺少站点目录 {d}/")
        files.extend(p for p in sorted(base.rglob("*")) if p.is_file())
    return files


def sha1_8(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 16), b""):
            h.update(chunk)
    return h.hexdigest()[:8].lower()


def inject_versions(files):
    """index.html 注入 ?v=sha1[:8], 返回 (文件 → 新内容) 覆盖表。"""
    index_path = SITE / "index.html"
    html = index_path.read_text("utf-8")
    for name in VERSIONED:
        src = SITE / name
        if not src.is_file():
            sys.exit(f"ERROR: 版本注入目标不存在 {name}")
        v = sha1_8(src)
        pattern = r"(?<=[\"'])" + re.escape(name) + r"(\?v=[^\"']*)?(?=[\"'])"
        html, n = re.subn(pattern, f"{name}?v={v}", html)
        if not n:
            print(f"WARN: index.html 里未找到 {name} 的引用, 未注入版本参数")
    return {index_path: html.encode("utf-8")}


def precheck(files, overrides):
    """官方清单预检: 入口体积 + 根绝对路径扫描。"""
    index_path = SITE / "index.html"
    size = len(overrides.get(index_path, index_path.read_bytes()))
    if size > MAX_INDEX_HTML:
        sys.exit(f"ERROR: 入口 index.html {size} 字节, 超过 Toy 1MB 硬上限 (错误码 307000)")

    errors = []
    for p in files:
        if p.suffix.lower() not in TEXT_EXTS:
            continue
        data = overrides.get(p)
        text = (data if data is not None else p.read_bytes()).decode("utf-8", "replace")
        for pat in ABS_PATH_PATTERNS:
            for m in re.finditer(pat, text):
                line = text[: m.start()].count("\n") + 1
                snippet = text[m.start() : m.start() + 60].split("\n")[0]
                errors.append(f"{p.relative_to(SITE)}:{line}  {snippet}")
    if errors:
        print("ERROR: 检测到根绝对路径引用 (Toy 在 /toy/<slug>/ 子路径下会 404 白屏):")
        for e in errors[:20]:
            print("  " + e)
        sys.exit(1)


def main():
    files = collect_files()
    overrides = inject_versions(files)
    precheck(files, overrides)

    if OUT.exists():
        OUT.unlink()

    total = 0
    with zipfile.ZipFile(OUT, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for p in files:
            arc = p.relative_to(SITE).as_posix()  # 必须 forward-slash 条目名
            data = overrides.get(p)
            if data is None:
                data = p.read_bytes()
            zf.writestr(zipfile.ZipInfo(arc, date_time=(2026, 1, 1, 0, 0, 0)), data)
            total += len(data)

    index_size = len(overrides[SITE / "index.html"])
    print(f"打包完成: {OUT}")
    print(f"  文件数: {len(files)}  解压总大小: {total / 1048576:.1f} MB  zip: {OUT.stat().st_size / 1048576:.1f} MB")
    print(f"  入口 index.html: {index_size} 字节 (上限 1MB)")
    print("上传: 把这个 zip 上传到 Toy (网页拖入或 toy CLI); 发布说明见 tools/TOY_DEPLOY.md")


if __name__ == "__main__":
    main()
