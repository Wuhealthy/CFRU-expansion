# bilibili Toy 发布指南

图鉴站的 Toy 发布流程。**以后每次站点更新都发 Toy**；GitHub Pages（deploy_pages.ps1）通道保留不动。

## 一次性准备

1. 安装 toy CLI（官方二进制，非 npm；需要 Windows PowerShell）:

   ```powershell
   irm https://boss.hdslb.com/toy-cli/toy/install.ps1 | iex
   toy version   # 验证, 推荐 v0.8.1+
   ```

2. 登录（OAuth，会自动开浏览器）:

   ```powershell
   toy login
   ```

## 每次更新发布

```powershell
# 1. 打包 (含官方清单预检: 入口体积/绝对路径; 产物 pokedex_site_toy_upload.zip)
python pokedex_site/tools/build_toy.py

# 2. 首次发布 (slug 一旦发布不可修改, 建议 cfru-dex)
toy create pokedex_site_toy_upload.zip --slug cfru-dex --visibility public
#    → CLI 返回 preview_url, 在浏览器确认无误后再提交:

# 3. 确认后用相同参数加 --yes 提交审核 (两段式, 官方安全模型)
toy create pokedex_site_toy_upload.zip --slug cfru-dex --visibility public --yes

# 后续更新 (id 来自首次 create 的输出, 也可用 toy mylist 查)
toy update <id> pokedex_site_toy_upload.zip          # 预览
toy update <id> pokedex_site_toy_upload.zip --yes    # 提交审核
```

审核状态: `toy stats <id>` / B 站站内作品页。分享链接记得带 `index.html`。

## 站点已做的 Toy 适配

- **相对路径**: 全站资源均为相对路径（build_toy.py 会扫描根绝对路径引用，命中即失败）。
- **safeArea 留白**: 页面引入官方 `toy-sdk.js`，用 `toy.onContainerChange()` 读取 `safeArea.top/bottom` 写入 CSS 变量；顶栏、正文、底栏和回到顶部按钮只在 App 内让开宿主栏，Web 端布局不变。
- **单一「更多」入口**: 顶栏的「更多」按钮已移除，统一由底部导航的「更多」打开同一个下拉面板，避免被胶囊导航遮挡。
- **hash 路由**: SPA 用 `#/` 路由，符合官方推荐，刷新/直达不 404。
- **SW 隔离**: `pwa.js` 检测 `/toy/<slug>/` 路径后跳过 Service Worker 注册（Toy 下 SW 会卡 CDN 更新、iframe 内必失败）；GH Pages 行为不变。
- **窗口层级**: `emu.html` 返回图鉴按钮改用 `window.parent`（Toy 下 `window.top` 是 B 站页面）。
- **SW 不打进包**: build_toy.py 排除 sw.js。
- **版本参数**: 打包时给 index.html 注入 `?v=<sha1>` （与 GH Pages 部署脚本同逻辑）。

## 限制与注意

- 入口 index.html 解压后必须 ≤1MB（错误码 307000）；本站入口约几 KB。
- 包总体积（含 39MB 精灵图 + 2.3MB 数据 + 2.1MB 悠GBA 内核 ≈ 44MB）是否超平台限额由服务端预检决定——`toy create` 若报大小错误，再评估裁剪精灵图分块。
- 模拟器的「全屏」依赖 B 站 iframe 的 `allowfullscreen` 授权；未授权时悠GBA 会提示浏览器不支持，属预期行为。
- 模拟器存档（OPFS/IndexedDB）在 B 站域名下按浏览器分区规则保存，清 B 站站点数据会丢失。
