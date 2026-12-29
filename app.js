/* 宝可战棋 · 火红物语 Toy
   复用 pokedex_site 的 data.js / 精灵图 / GBA 主题样式；
   云存档与排行榜走 B 站 Toy SDK (getCloudStorage / setCloudStorage / submitScore / getRankInfo)。 */
(() => {
"use strict";

const D = window.PKDX;
if (!D) { document.getElementById("app").innerHTML = '<div class="empty">图鉴数据未加载</div>'; return; }

/* ---------------- 基础工具 ---------------- */
const $ = s => document.querySelector(s);
const app = $("#app"), popup = $("#popup"), mask = $("#popup-mask"), toastEl = $("#toast");
const esc = s => String(s == null ? "" : s).replace(/[&<>"']/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));
const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
const fmtTime = ts => ts ? new Date(ts).toLocaleString("zh-CN", { hour12: false }) : "尚未同步";
let toastTimer = 0;
function toast(msg, kind) {
  toastEl.textContent = msg;
  toastEl.className = "tac-toast" + (kind ? " " + kind : "");
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => toastEl.classList.add("hidden"), 3600);
}
function showPopup(html) {
  popup.innerHTML = `<button class="close" onclick="hidePopup()">✕</button>` + html;
  mask.classList.remove("hidden");
  mountSprites(popup);
}
function hidePopup() { mask.classList.add("hidden"); }
window.hidePopup = hidePopup;
mask.addEventListener("click", e => { if (e.target === mask) hidePopup(); });
function setTheme(t) {
  document.documentElement.dataset.theme = t;
  try { localStorage.setItem("pkdx_theme", t); } catch (_) {}
  document.querySelectorAll("[data-theme-btn]").forEach(b => b.classList.toggle("on", b.dataset.themeBtn === t));
}
window.setTheme = setTheme;
try {
  const savedTheme = localStorage.getItem("pkdx_theme");
  if (savedTheme) setTheme(savedTheme);
} catch (_) {}
setTheme(document.documentElement.dataset.theme || "light");
function syncTopbarHeight() {
  const bar = document.querySelector(".topbar");
  if (bar) document.documentElement.style.setProperty("--topbar-h", bar.offsetHeight + "px");
}
window.addEventListener("resize", syncTopbarHeight);
syncTopbarHeight();

/* ---------------- 精灵图加密加载 (与图鉴站点一致) ---------------- */
const dataScript = document.querySelector('script[src*="data/data.js"]');
const SPR_BASE = dataScript && dataScript.src.includes("/pokedex_site/") ? "../pokedex_site/" : "";
const SPR_KEY = [0x5A, 0xC3, 0x11, 0x9E, 0x37, 0x6B, 0xD2, 0x84,
                 0x1F, 0xA6, 0x48, 0xE0, 0x73, 0xCB, 0x95, 0x2D];
const KIND_ID = { front: 0, icon: 1, front_shiny: 2 };
const SPRITE_CHUNK = 64;
const sprCache = {}, sprStore = {}, sprBundleJobs = {}, manifestVer = {};
let manifestReady = null;
window.__sprData = function (kind, id, b64) { sprStore[kind + id] = b64; };
function bundleOf(id) { return SPR_BASE + "sprites/bundle_" + Math.floor(id / SPRITE_CHUNK) + ".js"; }
function knownBundles() {
  if (!manifestReady) {
    manifestReady = fetch(SPR_BASE + "sprites/manifest.json").then(r => r.ok ? r.json() : null)
      .then(m => { Object.assign(manifestVer, (m && m.ver) || {}); return new Set((m && m.bundles) || []); })
      .catch(() => { manifestReady = null; return null; });
  }
  return manifestReady;
}
function ensureBundle(bundle) {
  if (!sprBundleJobs[bundle]) {
    const name = bundle.slice(bundle.lastIndexOf("/") + 1);
    const job = knownBundles().then(known => {
      if (known && !known.has(name)) throw new Error("missing bundle " + name);
      const v = manifestVer[name];
      return fetch(bundle + (v ? "?v=" + v : "")).then(r => { if (!r.ok) throw new Error("missing " + name); return r.text(); })
        .then(code => { (0, eval)(code); });
    });
    sprBundleJobs[bundle] = job;
    job.catch(() => { delete sprBundleJobs[bundle]; });
  }
  return sprBundleJobs[bundle];
}
function loadSprite(kind, id) {
  const key = kind + id;
  if (sprCache[key]) return sprCache[key];
  const p = ensureBundle(bundleOf(id)).then(() => {
    const b64 = sprStore[key];
    if (b64 == null) throw new Error("no sprite " + key);
    const bin = atob(b64), seed = (id * 31 + KIND_ID[kind] * 7) & 0xFF;
    const bytes = new Uint8Array(bin.length);
    for (let i = 0; i < bin.length; i++) bytes[i] = bin.charCodeAt(i) ^ SPR_KEY[(i + seed) % SPR_KEY.length];
    return createImageBitmap(new Blob([bytes], { type: kind === "icon" ? "image/png" : "image/webp" }));
  }).catch(err => { delete sprCache[key]; throw err; });
  sprCache[key] = p;
  return p;
}
const sprIO = new IntersectionObserver(entries => {
  entries.forEach(en => {
    if (!en.isIntersecting) return;
    sprIO.unobserve(en.target);
    drawSpriteCanvas(en.target);
  });
}, { rootMargin: "300px" });
function drawSpriteCanvas(cv) {
  const kind = cv.dataset.spr, id = +cv.dataset.id;
  loadSprite(kind, id).then(bmp => {
    cv.width = bmp.width; cv.height = bmp.height;
    cv.getContext("2d").drawImage(bmp, 0, 0);
  }).catch(() => {
    if (kind === "front") { cv.dataset.spr = "icon"; drawSpriteCanvas(cv); }
  });
}
function spriteCanvas(kind, id, cls) {
  return `<canvas class="${cls || ""}" data-spr="${kind}" data-id="${id}"></canvas>`;
}
function mountSprites(root) {
  (root || document).querySelectorAll("canvas[data-spr]:not([data-mounted])").forEach(cv => {
    cv.setAttribute("data-mounted", "1");
    sprIO.observe(cv);
  });
}
document.addEventListener("contextmenu", e => e.preventDefault());
document.addEventListener("dragstart", e => e.preventDefault());

/* ---------------- 图鉴数据索引 (前 28 号) ---------------- */
const TYPE_BY_ID = Object.fromEntries(D.types.map(t => [t.id, t]));
const MOVE_BY_ID = Object.fromEntries(D.moves.map(m => [m.id, m]));
const SPECIES_BY_ID = Object.fromEntries(D.species.map(s => [s.id, s]));
const POKEMON = [];
for (let id = 1; id <= 28; id++) {
  const s = SPECIES_BY_ID[id];
  if (s) POKEMON.push(s);
}
const pill = id => {
  const t = TYPE_BY_ID[id];
  return `<span class="pill small" style="background:${t ? t.color : "#999"}">${esc(t ? t.zh : "?")}</span>`;
};
const pills = ids => (ids || []).map(pill).join("");

/* 移动力：速度种族值 ≥100 → 4，<50 → 2，其余 → 3 */
function movePoints(sp) {
  const spe = sp.stats.spe;
  return spe >= 100 ? 4 : spe < 50 ? 2 : 3;
}
function statAt(base, level) { return Math.floor(base * (0.6 + level * 0.04)) + 5; }
function maxHpAt(sp, level) { return Math.floor(sp.stats.hp * (0.8 + level * 0.05)) + 10; }

/* 招式目标 → 战棋范围；接触 → 近战(1)，非接触 → 远程(2) */
function moveInfo(mid) {
  const m = MOVE_BY_ID[mid];
  if (!m) return null;
  const contact = !!(m.f && m.f[0]);
  let area = "single", side = "enemy", friendlyFire = false;
  if (m.target === "对方全体") { area = "cross"; side = "enemy"; }
  else if (m.target === "场上全体") { area = "3x3"; side = "all"; friendlyFire = true; }
  else if (m.target === "自身") { area = "self"; side = "self"; }
  let range = area === "self" ? 0 : (contact ? 1 : 2);
  if (area === "cross" || area === "3x3") range = Math.max(2, range);
  return {
    id: mid, zh: m.zh, type: m.type, power: m.power || 0, acc: m.acc || 100,
    split: m.split, priority: m.priority || 0, contact, target: m.target,
    area, side, friendlyFire, range,
  };
}
function speciesMoves(sp, level) {
  const out = [];
  for (const [lv, mid] of (sp.levelUp || [])) {
    if (lv > level || out.includes(mid)) continue;
    const mi = moveInfo(mid);
    if (!mi) continue;
    if (mi.power > 0 && ["single", "cross", "3x3"].includes(mi.area)) out.push(mid);
    else if (mi.power === 0 && mi.area === "self") out.push(mid);  // 自身强化技
  }
  return out.slice(-6);
}
function typeEff(atkType, defTypes) {
  let eff = 1;
  for (const dt of defTypes || []) {
    const row = D.typeChart[String(atkType)] || {};
    eff *= row[String(dt)] == null ? 1 : Number(row[String(dt)]);
  }
  return eff;
}

/* ---------------- B 站 Toy SDK: 云存档 / 排行榜 ---------------- */
const CLOUD_KEY = "pk_tactics_save";
const SAVE_KEY = "pk_tactics_save";
const BOARD_SCORE = 1, BOARD_BOX = 2;
const RANK_LIMIT = 100;
let supportCache = null;
function toySdk() {
  const sdk = window.toy;
  return sdk && typeof sdk.isSupport === "function" ? sdk : null;
}
function delay(ms) { return new Promise(r => setTimeout(r, ms)); }
function withTimeout(p, ms = 12000) {
  return Promise.race([p, delay(ms).then(() => { throw { type: "timeout", message: "连接 B 站超时" }; })]);
}
function cloudSupported() {
  if (supportCache !== null) return Promise.resolve(supportCache);
  const sdk = toySdk();
  if (!sdk) { supportCache = false; return Promise.resolve(false); }
  return Promise.all(["getCloudStorage", "setCloudStorage"].map(m => sdk.isSupport(m).catch(() => false)))
    .then(r => (supportCache = r.every(Boolean)))
    .catch(() => (supportCache = false));
}
function rankSupported() {
  const sdk = toySdk();
  if (!sdk || typeof sdk.submitScore !== "function") return Promise.resolve(false);
  return Promise.all(["submitScore", "getRankInfo", "onContainerChange"].map(m => sdk.isSupport(m).catch(() => false)))
    .then(r => r.every(Boolean)).catch(() => false);
}
async function sdkCall(fn) {
  const sdk = toySdk();
  if (!sdk) throw { message: "当前环境不支持 B 站 Toy SDK" };
  for (let i = 0; ; i++) {
    try { return await withTimeout(Promise.resolve().then(fn)); }
    catch (e) {
      if (e && (e.code === 307044 || e.code === "307044") && i < 1) {
        await delay(1500 + Math.random() * 800);
        continue;
      }
      throw e;
    }
  }
}
function errText(e) {
  if (e && e.type === "timeout") return "连接超时，请在 B 站 App 内打开宝可战棋";
  if (e && (e.code === 307044 || e.code === "307044")) return "请求太频繁，请稍后再试";
  return (e && e.message) ? e.message : "操作失败";
}

/* ---------------- 存档状态 ---------------- */
function defaultSave() {
  return { v: 1, box: [1, 4, 7], team: [1, 4, 7], wins: 0, bestFloor: 0, bestScore: 0, cloudUpdated: 0, run: null };
}
let S = defaultSave();
function loadLocal() {
  try {
    const raw = localStorage.getItem(SAVE_KEY);
    if (!raw) return;
    const o = JSON.parse(raw);
    if (o && o.v === 1 && Array.isArray(o.box)) {
      S = Object.assign(defaultSave(), o);
      S.box = [...new Set(S.box.filter(id => SPECIES_BY_ID[id] && id <= 28))];
      if (!S.box.length) S.box = [1, 4, 7];
      S.team = [...new Set((S.team || []).filter(id => S.box.includes(id)))].slice(0, 3);
      if (!S.team.length) S.team = S.box.slice(0, 3);
    }
  } catch (_) {}
}
function saveLocal() {
  try { localStorage.setItem(SAVE_KEY, JSON.stringify(S)); } catch (_) {}
}
function scoreOf() {
  return Math.min(16777215, S.wins * 100 + S.bestFloor * 1000 + S.box.length * 10);
}

/* 云存档: 上传本地 / 从云端恢复 */
window.cloudUpload = async function () {
  const ok = await cloudSupported();
  if (!ok) { toast("当前浏览器不支持云存档，请在 B 站 App 内打开", "err"); return; }
  toast("正在上传云存档…");
  try {
    await sdkCall(() => toySdk().setCloudStorage({ [CLOUD_KEY]: JSON.stringify(S) }));
    S.cloudUpdated = Date.now();
    saveLocal();
    toast("云存档已更新 ✅", "ok");
    if (location.hash === "#/" || !location.hash) renderHome();
  } catch (e) { toast("上传失败：" + errText(e), "err"); }
};
window.cloudDownload = async function () {
  const ok = await cloudSupported();
  if (!ok) { toast("当前浏览器不支持云存档，请在 B 站 App 内打开", "err"); return; }
  toast("正在读取云存档…");
  try {
    const res = await sdkCall(() => toySdk().getCloudStorage([CLOUD_KEY]));
    const raw = res && res[CLOUD_KEY];
    if (!raw) { toast("云端还没有存档，请先点「手动更新云存档」上传", "err"); return; }
    const o = typeof raw === "string" ? JSON.parse(raw) : raw;
    if (!o || o.v !== 1 || !Array.isArray(o.box)) throw { message: "云端存档格式无效" };
    S = Object.assign(defaultSave(), o);
    saveLocal();
    toast("已从云端恢复存档 ✅", "ok");
    route();
  } catch (e) { toast("恢复失败：" + errText(e), "err"); }
};
window.cloudSyncMenu = function () {
  cloudSupported().then(ok => showPopup(`
    <h2>☁ 云存档</h2>
    <div class="mv-desc">${ok
      ? "云存档保存在 B 站 Toy 云端，换设备打开即可恢复；本页不会自动覆盖云端，需要手动更新。"
      : "当前环境未检测到 B 站 Toy 云存档能力。请在 <b>B 站 App</b> 内打开宝可战棋，或先用下方「备份 / 导入」手动保存。"}</div>
    <div class="sync-actions" style="margin-top:14px">
      <button type="button" class="cm-btn" ${ok ? "" : "disabled"} onclick="hidePopup();cloudUpload()">⬆ 上传本地到云端</button>
      <button type="button" class="cm-btn ghost" ${ok ? "" : "disabled"} onclick="hidePopup();cloudDownload()">⬇ 从云端恢复</button>
      <button type="button" class="cm-btn ghost" onclick="hidePopup();exportBackup()">📦 导出本地备份</button>
      <label class="cm-btn ghost" for="tac-import-file">📥 导入备份</label>
      <input id="tac-import-file" type="file" accept=".json" class="hidden" onchange="importBackup(this)">
    </div>
    <div class="cm-note">上次云端更新：${esc(fmtTime(S.cloudUpdated))}</div>`));
};
window.exportBackup = function () {
  const blob = new Blob([JSON.stringify(S, null, 2)], { type: "application/json" });
  const a = document.createElement("a");
  a.href = URL.createObjectURL(blob);
  a.download = "pokemon_tactics_save.json";
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  toast("已导出本地备份", "ok");
};
window.importBackup = function (inp) {
  const f = inp.files && inp.files[0];
  if (!f) return;
  const rd = new FileReader();
  rd.onload = () => {
    try {
      const o = JSON.parse(rd.result);
      if (!o || o.v !== 1 || !Array.isArray(o.box)) throw new Error("格式不符");
      S = Object.assign(defaultSave(), o);
      saveLocal(); hidePopup(); route(); toast("备份导入成功 ✅", "ok");
    } catch (_) { toast("导入失败：不是有效的宝可战棋存档", "err"); }
  };
  rd.readAsText(f);
};

/* ---------------- 排行榜 (B 站 Toy 官方排行榜) ---------------- */
const RANK_CACHE_KEY = "pk_tactics_rank_cache";
let rankCache = {};
try { rankCache = JSON.parse(sessionStorage.getItem(RANK_CACHE_KEY) || "{}") || {}; } catch (_) {}
function rankCacheSave() { try { sessionStorage.setItem(RANK_CACHE_KEY, JSON.stringify(rankCache)); } catch (_) {} }
function normEntry(e) {
  const u = (e && (e.user || e.userInfo)) || {};
  return {
    score: Math.max(0, Math.round(+((e && e.score) || 0))),
    name: u.nickname || u.name || u.uname || (e && e.nickname) || "训练家",
    avatar: u.avatar || u.avatarUrl || u.face || (e && e.avatar) || "",
  };
}
async function rankFetch(board) {
  let info;
  try {
    info = await sdkCall(() => toySdk().getRankInfo({ board, period: "all", limit: RANK_LIMIT }));
  } catch (e) {
    if (e && /not.?supported|unsupported/i.test((e.message || "") + (e.type || ""))) {
      const list = await sdkCall(() => toySdk().getRankList({ board, period: "all", limit: RANK_LIMIT }));
      return { total: 0, list: (Array.isArray(list) ? list : (list && list.list) || []).map(normEntry) };
    }
    throw e;
  }
  const arr = Array.isArray(info && info.list) ? info.list : [];
  return { total: (info && +info.total) || 0, list: arr.map(normEntry) };
}
async function submitRank(board, score) {
  const ok = await rankSupported();
  if (!ok) return false;
  const subKey = "pk_tactics_rank_sub_" + board;
  const last = +localStorage.getItem(subKey) || 0;
  if (score <= 0 || score <= last) return false;
  try {
    await sdkCall(() => toySdk().submitScore({ board, score }));
    localStorage.setItem(subKey, String(score));
    return true;
  } catch (_) { return false; }
}
function scheduleRankSubmit() {
  const sdk = toySdk();
  if (!sdk) return;
  clearTimeout(scheduleRankSubmit.timer);
  scheduleRankSubmit.timer = setTimeout(async () => {
    const ok = await submitRank(BOARD_SCORE, scoreOf());
    if (ok) await submitRank(BOARD_BOX, S.box.length);
  }, 3000);
}
window.rankPush = async function () {
  const ok = await rankSupported();
  if (!ok) { toast("排行榜需在 B 站 App 内打开", "err"); return; }
  toast("正在上报成绩…");
  const a = await submitRank(BOARD_SCORE, scoreOf());
  const b = await submitRank(BOARD_BOX, S.box.length);
  toast(a || b ? "成绩已上报 🏆" : "当前成绩未超过已上榜记录", a || b ? "ok" : "");
  if (rankTab) rankRefresh();
};
let rankTab = "score";
window.rankSetTab = function (t) { rankTab = t; renderRank(); };
window.rankRefresh = async function () {
  const body = $("#rank-body");
  if (body) body.innerHTML = '<div class="empty">榜单加载中…</div>';
  const board = rankTab === "score" ? BOARD_SCORE : BOARD_BOX;
  try {
    const data = await rankFetch(board);
    rankCache[rankTab] = { total: data.total, list: data.list, ts: Date.now() };
    rankCacheSave();
    if (location.hash === "#/rank") renderRankData();
  } catch (e) {
    if (body) body.innerHTML = `<div class="rank-empty">😥 ${esc(errText(e))}<br><button class="cm-btn ghost" style="margin-top:12px" onclick="rankRefresh()">重试</button></div>`;
  }
};
function renderRankData() {
  const body = $("#rank-body");
  if (!body) return;
  const c = rankCache[rankTab];
  if (!c || !c.list.length) {
    body.innerHTML = '<div class="rank-empty">还没有玩家上榜，来当第一个吧！</div>';
    return;
  }
  const medals = ["🥇", "🥈", "🥉"];
  body.innerHTML = c.list.map((e, i) => `
    <div class="rank-row${i < 3 ? " top" : ""}">
      <span class="rank-no">${medals[i] || (i + 1)}</span>
      ${e.avatar ? `<img class="rank-avatar" src="${esc(e.avatar)}" alt="">` : ""}
      <span class="rank-name">${esc(e.name)}</span>
      <span class="rank-score">${e.score}</span>
    </div>`).join("") + `<div class="tac-note">共 ${c.total || c.list.length} 位训练家上榜 · 更新于 ${fmtTime(c.ts)}</div>`;
}
function renderRank() {
  rankSupported().then(ok => {
    if (location.hash !== "#/rank") return;
    app.innerHTML = `
      <div class="page-title">玩家排行榜</div>
      <div class="page-sub">和所有训练家一起比拼战棋战绩。数据由 B 站官方排行榜记录，进入页面读取一次，点「刷新榜单」手动更新。</div>
      <div class="rank-tabs">
        <button type="button" class="rank-tab${rankTab === "score" ? " on" : ""}" onclick="rankSetTab('score')">⚔ 战棋积分榜</button>
        <button type="button" class="rank-tab${rankTab === "box" ? " on" : ""}" onclick="rankSetTab('box')">🎒 仓库收集榜</button>
      </div>
      <div class="tac-actions" style="margin-bottom:14px">
        <button type="button" class="cm-btn" ${ok ? "" : "disabled"} onclick="rankPush()">📤 上报我的成绩</button>
        <button type="button" class="cm-btn ghost" ${ok ? "" : "disabled"} onclick="rankRefresh()">🔄 刷新榜单</button>
      </div>
      <div id="rank-body">${ok ? '<div class="empty">榜单加载中…</div>' : '<div class="rank-empty">🏆 排行榜需在 <b>B 站 App</b> 内打开「宝可战棋」使用。</div>'}</div>
      <div class="tac-note">· 积分 = 胜场×100 + 最高通关层×1000 + 仓库宝可梦数×10（只增不减）。<br>
      · 仓库收集榜按已拥有的不同宝可梦数排名（共 28 种）。</div>`;
    if (ok) {
      if (!rankCache[rankTab]) rankRefresh();
      else renderRankData();
    }
  });
}

/* ---------------- 战棋核心规则 ---------------- */
const TERRAIN = {
  ".": { name: "平地", cost: 1, pass: true },
  g: { name: "草丛", cost: 1, pass: true, damageMul: 0.8 },
  w: { name: "浅水", cost: 2, pass: true },
  "#": { name: "岩障", cost: 99, pass: false },
  l: { name: "熔岩", cost: 1, pass: true, endDamage: 5 },
};
const TEMPLATES = [
  ["..g..g..", ".gg..gg.", "...ww...", "..gwwg..", "..gwwg..", "...ww...", ".gg..gg.", "..g..g.."],
  ["........", ".#....#.", "..gggg..", "..gllg..", "..gllg..", "..gggg..", ".#....#.", "........"],
  ["........", "..#..#..", "...gg...", ".g.ww.g.", ".g.ww.g.", "...gg...", "..#..#..", "........"],
  [".g....g.", "gg.gg.gg", "..g..g..", ".ww..ww.", ".ww..ww.", "..g..g..", "gg.gg.gg", ".g....g."],
];
const SIZE = 8;
const dist = (x1, y1, x2, y2) => Math.abs(x1 - x2) + Math.abs(y1 - y2);
let uidSeq = 1;
let selUid = null, selMove = null, moveMap = {}, atkSet = new Set(), busy = false;
const run = () => S.run;

function makeUnit(spId, side, x, y, level, hpBonus) {
  const sp = SPECIES_BY_ID[spId];
  const maxHp = maxHpAt(sp, level) + (hpBonus || 0);
  return {
    uid: uidSeq++, spId, side, x, y, level, hp: maxHp, maxHp,
    moves: speciesMoves(sp, level), pp: {}, moved: false, acted: false,
    buffs: { atk: 0, def: 0 },
  };
}
function enemyPool(floor, battle) {
  const tier = (floor - 1) * 4 + battle;
  let pool = POKEMON.filter(p => p.dex <= Math.min(28, 6 + tier * 3));
  if (!pool.length) pool = POKEMON.slice(0, 6);
  return pool.map(p => p.id);
}
function setupBattle() {
  const r = run();
  const tpl = TEMPLATES[(r.floor - 1) * 4 + (r.battle - 1) % 4] || TEMPLATES[0];
  r.terrain = tpl.map(row => row.split(""));
  r.units = [];
  r.turn = 1;
  r.phase = "player";
  r.log = [];
  r.result = null;
  const level = 3 + (r.floor - 1) * 2 + (r.battle === 4 ? 1 : 0);
  const playerCells = [[0, 1], [0, 4], [1, 2], [1, 5], [0, 6]];
  S.team.forEach((id, i) => {
    const [x, y] = playerCells[i] || [0, i];
    const u = makeUnit(id, "player", x, y, level, r.teamBonus || 0);
    u.hp = Math.min(u.maxHp, Math.max(1, r.teamHeal ? u.maxHp : u.hp));
    r.units.push(u);
  });
  const pool = enemyPool(r.floor, r.battle);
  const count = r.battle === 4 ? 3 : Math.min(3, 2 + (r.battle >= 2 ? 1 : 0));
  const enemyCells = [[7, 1], [7, 6], [6, 3], [6, 5]];
  for (let i = 0; i < count; i++) {
    const id = pool[(r.floor * 7 + r.battle * 3 + i * 5 + (r.seed || 0)) % pool.length];
    const [x, y] = enemyCells[i];
    const u = makeUnit(id, "enemy", x, y, level, r.battle === 4 ? 12 : 0);
    if (r.battle === 4) { u.maxHp += 8; u.hp = u.maxHp; }  // 首领强化
    r.units.push(u);
  }
  r.teamHeal = false;
  r.teamBonus = 0;
  r.seed = (r.seed || 0) + 1;
  selUid = selMove = null; moveMap = {}; atkSet = new Set();
  log(`<b>第 ${r.floor} 层 · 第 ${r.battle} 战${r.battle === 4 ? "（首领战）" : ""}</b> 开始！`);
  saveLocal();
}
function log(msg) {
  const r = run();
  if (!r) return;
  r.log.push(msg);
  if (r.log.length > 60) r.log.shift();
}
function unitAt(x, y) { return run() ? run().units.find(u => u.hp > 0 && u.x === x && u.y === y) : null; }
function alive(side) { return run().units.filter(u => u.hp > 0 && u.side === side); }

/* Dijkstra 计算可达格；浅水消耗 2，岩障不可通行，敌方不可穿过，友方可穿过不可停留 */
function reachable(u) {
  const r = run(), mp = movePoints(SPECIES_BY_ID[u.spId]);
  const cost = { [u.x + "," + u.y]: 0 };
  const q = [{ x: u.x, y: u.y, c: 0 }];
  while (q.length) {
    q.sort((a, b) => a.c - b.c);
    const cur = q.shift();
    const curKey = cur.x + "," + cur.y;
    if (cur.c > (cost[curKey] === undefined ? 99 : cost[curKey])) continue;
    for (const [dx, dy] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) {
      const nx = cur.x + dx, ny = cur.y + dy;
      if (nx < 0 || ny < 0 || nx >= SIZE || ny >= SIZE) continue;
      const ter = TERRAIN[r.terrain[ny][nx]];
      if (!ter || !ter.pass) continue;
      const occ = unitAt(nx, ny);
      if (occ && occ.side !== u.side) continue;
      const nc = cur.c + ter.cost;
      if (nc > mp) continue;
      const k = nx + "," + ny;
      if (nc < (cost[k] === undefined ? 99 : cost[k])) { cost[k] = nc; q.push({ x: nx, y: ny, c: nc }); }
    }
  }
  const out = {};
  for (const [k, c] of Object.entries(cost)) {
    const [x, y] = k.split(",").map(Number);
    if (x === u.x && y === u.y) continue;
    const occ = unitAt(x, y);
    if (!occ || occ.uid === u.uid) out[k] = c;
  }
  return out;
}
function areaCells(cx, cy, area) {
  if (area === "self") return [[cx, cy]];
  if (area === "cross") return [[cx, cy], [cx + 1, cy], [cx - 1, cy], [cx, cy + 1], [cx, cy - 1]];
  if (area === "3x3") {
    const cells = [];
    for (let dx = -1; dx <= 1; dx++) for (let dy = -1; dy <= 1; dy++) cells.push([cx + dx, cy + dy]);
    return cells;
  }
  return [[cx, cy]];
}
/* 返回可点击的目标格集合 */
function targetSet(u, mi) {
  const out = new Set();
  for (let x = 0; x < SIZE; x++) for (let y = 0; y < SIZE; y++) {
    const d = dist(u.x, u.y, x, y);
    if (mi.area === "self" ? d !== 0 : (d === 0 || d > mi.range)) continue;
    if (mi.area === "single") {
      const t = unitAt(x, y);
      if (t && t.side === "enemy") out.add(x + "," + y);
    } else if (mi.side === "enemy") {
      if (areaCells(x, y, mi.area).some(([ax, ay]) => {
        const t = ax >= 0 && ay >= 0 && ax < SIZE && ay < SIZE ? unitAt(ax, ay) : null;
        return t && t.side === "enemy";
      })) out.add(x + "," + y);
    } else {
      out.add(x + "," + y);  // 场上全体：中心格任意（射程内）
    }
  }
  return out;
}
function calcDamage(att, def, mi) {
  if (!mi.power) return 0;
  const aSp = SPECIES_BY_ID[att.spId], dSp = SPECIES_BY_ID[def.spId];
  const atkBase = mi.split === "特殊" ? aSp.stats.spa : aSp.stats.atk;
  const defBase = mi.split === "特殊" ? dSp.stats.spd : dSp.stats.def;
  const atk = statAt(atkBase, att.level) * (1 + att.buffs.atk * 0.15);
  const defStat = Math.max(1, statAt(defBase, def.level) * (1 + def.buffs.def * 0.15));
  const eff = typeEff(mi.type, dSp.types);
  if (eff === 0) return 0;
  const stabAtk = aSp.types.includes(mi.type) ? 1.2 : 1;
  const ter = TERRAIN[run().terrain[def.y][def.x]] || {};
  const rand = 0.9 + Math.random() * 0.2;
  const raw = (mi.power * (att.level + 10) / 100) * (atk / defStat) * eff * stabAtk * (ter.damageMul || 1) * rand;
  return Math.max(1, Math.round(raw + 1));
}
function useMove(att, mid, cx, cy) {
  const mi = moveInfo(mid);
  if (!mi) return;
  att.acted = true;
  if (mi.area === "self" && !mi.power) {
    if (/回复|光合作用|睡觉|生蛋/.test(mi.zh)) att.hp = Math.min(att.maxHp, att.hp + Math.round(att.maxHp * 0.3));
    else att.buffs.atk = Math.min(2, att.buffs.atk + 1);
    log(`<b>${esc(attName(att))}</b> 使用了 ${esc(mi.zh)}！`);
    return;
  }
  log(`<b>${esc(attName(att))}</b> 使用了 ${esc(mi.zh)}${mi.area === "cross" ? "（十字范围）" : mi.area === "3x3" ? "（九宫格，不分敌我）" : ""}！`);
  const cells = areaCells(cx, cy, mi.area);
  for (const [ax, ay] of cells) {
    if (ax < 0 || ay < 0 || ax >= SIZE || ay >= SIZE) continue;
    const t = unitAt(ax, ay);
    if (!t || t.uid === att.uid) continue;  // 释放者自身免疫
    if (mi.side === "enemy" && t.side === att.side) continue;
    if (mi.side === "all" && t.side === att.side && !mi.friendlyFire) continue;
    const eff = typeEff(mi.type, SPECIES_BY_ID[t.spId].types);
    if (eff === 0) { log(`  → ${esc(attName(t))} 不受影响`); continue; }
    const dmg = calcDamage(att, t, mi);
    t.hp = Math.max(0, t.hp - dmg);
    const tag = eff > 1 ? " 效果拔群！" : eff < 1 ? " 效果不佳…" : "";
    log(`  → ${esc(attName(t))} 受到 <b>${dmg}</b> 点伤害${tag}`);
    if (t.hp <= 0) log(`  → <b>${esc(attName(t))}</b> 退场！`);
  }
}
function attName(u) { return SPECIES_BY_ID[u.spId].zh; }
function checkOutcome() {
  const r = run();
  if (!alive("enemy").length) { r.result = "win"; onBattleWin(); return true; }
  if (!alive("player").length) { r.result = "lose"; onBattleLose(); return true; }
  return false;
}
function onBattleWin() {
  const r = run();
  S.wins++;
  S.bestFloor = Math.max(S.bestFloor, r.floor);
  const killed = [...new Set(r.units.filter(u => u.side === "enemy").map(u => u.spId))];
  const gained = killed.filter(id => !S.box.includes(id));
  gained.forEach(id => S.box.push(id));
  S.bestScore = Math.max(S.bestScore, scoreOf());
  saveLocal();
  scheduleRankSubmit();
  log(`<b>战斗胜利！</b>${gained.length ? " 新收录：" + gained.map(id => SPECIES_BY_ID[id].zh).join("、") : ""}`);
  if (r.floor === 3 && r.battle === 4) {
    showPopup(`
      <h2>🏆 全层通关！</h2>
      <div class="mv-desc">你带领队伍打穿了 3 层共 12 场战棋，战绩 <b>${scoreOf()}</b> 分！</div>
      <div class="tac-actions" style="margin-top:14px">
        <button class="cm-btn" onclick="hidePopup();rewardPick('new')">🎁 领取通关奖励</button>
        <button class="cm-btn ghost" onclick="hidePopup();cloudUpload()">☁ 更新云存档</button>
        <button class="cm-btn ghost" onclick="hidePopup();location.hash='#/rank'">🏆 看排行榜</button>
      </div>`);
    return;
  }
  const locked = POKEMON.filter(p => !S.box.includes(p.id));
  const choices = [];
  if (locked.length) {
    const p = locked[Math.floor(Math.random() * locked.length)];
    choices.push({ key: "mon:" + p.id, title: `🎁 收录 ${p.zh}`, desc: `将 #${String(p.dex).padStart(3, "0")} ${p.zh} 加入宝可梦仓库` });
  }
  choices.push({ key: "heal", title: "💚 全队回复", desc: "下一战我方全员以满血出战" });
  choices.push({ key: "hp", title: "⬆ 全队强化", desc: "下一战我方全员 HP 上限 +6" });
  showPopup(`
    <h2>战斗胜利！选择奖励</h2>
    <div class="mv-desc">已击败 ${killed.length} 只宝可梦${gained.length ? "，新收录 " + gained.length + " 种" : ""}。任选一项继续：</div>
    <div class="tac-movelist">${choices.map(c => `
      <div class="detail-move" style="cursor:pointer" onclick="hidePopup();rewardPick('${c.key}')">
        <b>${esc(c.title)}</b><br><span class="muted">${esc(c.desc)}</span>
      </div>`).join("")}</div>`);
}
window.rewardPick = function (key) {
  const r = run();
  if (!r) return;
  if (key.startsWith("mon:")) {
    const id = +key.slice(4);
    if (!S.box.includes(id)) S.box.push(id);
    toast(`已收录 ${SPECIES_BY_ID[id].zh}！`, "ok");
  } else if (key === "heal") r.teamHeal = true;
  else if (key === "hp") r.teamBonus = (r.teamBonus || 0) + 6;
  if (r.floor === 3 && r.battle === 4) {
    S.run = null; saveLocal(); scheduleRankSubmit(); location.hash = "#/";
    return;
  }
  if (r.battle < 4) r.battle++;
  else { r.floor++; r.battle = 1; }
  setupBattle();
  route();
};
function onBattleLose() {
  log("<b>战败…</b> 调整队伍再来一次吧！");
  showPopup(`
    <h2>战斗失败</h2>
    <div class="mv-desc">队伍全部退场。宝可梦仓库与已有战绩已保留，可以重新编队再战。</div>
    <div class="tac-actions" style="margin-top:14px">
      <button class="cm-btn" onclick="hidePopup();startNewRun()">⚔ 重新开始挑战</button>
      <button class="cm-btn ghost" onclick="hidePopup();location.hash='#/box'">🎒 调整仓库队伍</button>
      <button class="cm-btn ghost" onclick="hidePopup();location.hash='#/'">🏠 返回开始</button>
    </div>`);
}

/* ---------------- 交互流程 ---------------- */
function selectUnit(u) {
  selUid = u.uid; selMove = null;
  moveMap = u.side === "player" && !u.moved ? reachable(u) : {};
  atkSet = new Set();
  renderBattle();
}
function defaultMoveId(u) {
  const atk = u.moves.find(mid => moveInfo(mid) && moveInfo(mid).power > 0);
  return atk != null ? atk : (u.moves[0] != null ? u.moves[0] : null);
}
function refreshAttackHighlights(u) {
  const mi = selMove != null ? moveInfo(selMove) : (defaultMoveId(u) != null ? moveInfo(defaultMoveId(u)) : null);
  atkSet = mi ? targetSet(u, mi) : new Set();
  moveMap = {};
}
window.tacTileClick = function (x, y) {
  if (busy || !run() || run().result || run().phase !== "player") return;
  const u = unitAt(x, y), sel = run().units.find(t => t.uid === selUid);
  const k = x + "," + y;
  if (sel && sel.side === "player" && !sel.acted) {
    const mi = selMove != null ? moveInfo(selMove) : null;
    if (mi && atkSet.has(k)) {
      useMove(sel, mi.id, x, y);
      selUid = selMove = null; moveMap = {}; atkSet = new Set();
      if (!checkOutcome()) renderBattle();
      return;
    }
    if (!sel.moved && moveMap[k] != null) {
      sel.x = x; sel.y = y; sel.moved = true;
      const ter = TERRAIN[run().terrain[y][x]] || {};
      log(`<b>${esc(attName(sel))}</b> 移动到 (${x + 1},${y + 1})${ter.name !== "平地" ? " · " + ter.name : ""}`);
      selMove = defaultMoveId(sel);
      refreshAttackHighlights(sel);
      renderBattle();
      return;
    }
  }
  if (u && u.side === "player" && !u.acted) { selectUnit(u); return; }
  if (sel && k === sel.x + "," + sel.y && sel.moved && !sel.acted) {
    selMove = sel.moves.length ? sel.moves[0] : null;
    refreshAttackHighlights(sel); renderBattle(); return;
  }
  selUid = selMove = null; moveMap = {}; atkSet = new Set();
  renderBattle();
};
window.tacPickMove = function (mid) {
  const sel = run() && run().units.find(t => t.uid === selUid);
  if (!sel || sel.side !== "player" || sel.acted) return;
  selMove = +mid;
  refreshAttackHighlights(sel);
  renderBattle();
};
window.tacWait = function () {
  const sel = run() && run().units.find(t => t.uid === selUid);
  if (!sel || sel.side !== "player" || sel.acted) return;
  sel.acted = true;
  selUid = selMove = null; moveMap = {}; atkSet = new Set();
  renderBattle();
};
window.tacEndTurn = async function () {
  if (busy || !run() || run().result || run().phase !== "player") return;
  busy = true;
  const r = run();
  r.phase = "enemy";
  selUid = selMove = null; moveMap = {}; atkSet = new Set();
  r.units.forEach(u => { if (u.side === "player") { u.moved = false; u.acted = false; } });
  renderBattle();
  await delay(220);
  for (const e of alive("enemy")) {
    if (location.hash !== "#/battle" || r.result) break;
    await enemyAct(e);
    if (checkOutcome()) break;
    renderBattle();
    await delay(180);
  }
  if (!r.result) {
    /* 回合结束：熔岩伤害 */
    for (const u of r.units.filter(u => u.hp > 0)) {
      const ter = TERRAIN[r.terrain[u.y][u.x]] || {};
      if (ter.endDamage) {
        u.hp = Math.max(0, u.hp - ter.endDamage);
        log(`${esc(attName(u))} 在熔岩上受到 ${ter.endDamage} 点伤害`);
      }
    }
    if (!checkOutcome()) {
      r.turn++;
      r.phase = "player";
      r.units.forEach(u => { u.moved = false; u.acted = false; });
      log(`<b>第 ${r.turn} 回合</b> · 我方阶段`);
    }
  }
  busy = false;
  renderBattle();
};
function enemyAct(e) {
  const r = run(), players = alive("player");
  if (!players.length) return Promise.resolve();
  const myMoves = e.moves.map(moveInfo).filter(Boolean).filter(mi => mi.power > 0);
  if (!myMoves.length) return Promise.resolve();
  const canHitFrom = (x, y) => {
    const fake = { ...e, x, y };
    const candidates = [];
    for (const mi of myMoves) {
      for (const cell of targetSet(fake, mi)) {
        for (const [ax, ay] of areaCells(...cell.split(",").map(Number), mi.area)) {
          if (ax < 0 || ay < 0 || ax >= SIZE || ay >= SIZE) continue;
          const t = unitAt(ax, ay);
          if (t && t.side === "player") candidates.push({ mi, cx: +cell.split(",")[0], cy: +cell.split(",")[1], target: t });
        }
      }
    }
    return candidates;
  };
  let best = null;
  const spots = [{ x: e.x, y: e.y }, ...Object.keys(reachable(e)).map(k => {
    const [x, y] = k.split(",").map(Number); return { x, y };
  })];
  for (const s of spots) {
    for (const c of canHitFrom(s.x, s.y)) {
      const eff = typeEff(c.mi.type, SPECIES_BY_ID[c.target.spId].types);
      const score = (1 - c.target.hp / c.target.maxHp) * 50 + c.mi.power * eff - dist(s.x, s.y, c.target.x, c.target.y);
      if (!best || score > best.score) best = { ...c, x: s.x, y: s.y, score };
    }
  }
  if (best) {
    if (best.x !== e.x || best.y !== e.y) {
      e.x = best.x; e.y = best.y; e.moved = true;
      log(`${esc(attName(e))} 移动至 (${e.x + 1},${e.y + 1})`);
    }
    useMove(e, best.mi.id, best.cx, best.cy);
    return Promise.resolve();
  }
  /* 无法攻击：向最近我方靠近 */
  const near = players.slice().sort((a, b) => dist(e.x, e.y, a.x, a.y) - dist(e.x, e.y, b.x, b.y))[0];
  const reach = reachable(e);
  const keys = Object.keys(reach);
  if (keys.length) {
    keys.sort((a, b) => {
      const [ax, ay] = a.split(",").map(Number), [bx, by] = b.split(",").map(Number);
      return dist(ax, ay, near.x, near.y) - dist(bx, by, near.x, near.y);
    });
    const [x, y] = keys[0].split(",").map(Number);
    e.x = x; e.y = y; e.moved = true;
    log(`${esc(attName(e))} 向 ${esc(attName(near))} 靠近`);
  }
  return Promise.resolve();
}

/* ---------------- 渲染 ---------------- */
function navActive(name) {
  document.querySelectorAll("[data-nav],[data-bnav]").forEach(a => {
    a.classList.toggle("active", a.dataset.nav === name);
    a.classList.toggle("on", a.dataset.bnav === name);
  });
}
function renderHome() {
  navActive("home");
  const hasRun = !!run();
  const cloudOk = supportCache;
  app.innerHTML = `
    <div class="tac-hero">
      <span class="pokeball" style="width:34px;height:34px"></span>
      <h1>宝可战棋</h1>
      <div class="page-sub">火红物语 · 8×8 属性克制战棋 · 图鉴前 28 号宝可梦</div>
      <div class="tac-badges">
        <span class="tac-badge ${cloudOk === false ? "off" : "on"}">${cloudOk === false ? "云存档需 B 站 App" : "☁ B 站 Toy 云存档"}</span>
        <span class="tac-badge on">🏆 玩家排行榜</span>
        <span class="tac-badge">接触=近战 / 非接触=远程</span>
        <span class="tac-badge">速度决定移动力</span>
      </div>
    </div>
    <div class="tac-grid">
      <div class="tac-block">
        <h2>开始界面</h2>
        <div class="tac-summary">
          <div class="tac-stat"><b>${S.box.length} / 28</b><span>仓库宝可梦</span></div>
          <div class="tac-stat"><b>${S.wins}</b><span>累计胜场</span></div>
          <div class="tac-stat"><b>${S.bestFloor} / 3</b><span>最高层数</span></div>
          <div class="tac-stat"><b>${scoreOf()}</b><span>战棋积分</span></div>
        </div>
        <div class="tac-cloud">
          <span><i class="tac-dot ${S.cloudUpdated ? "ok" : "warn"}"></i>云存档：${esc(fmtTime(S.cloudUpdated))}</span>
          <button type="button" class="cm-btn mini" onclick="cloudSyncMenu()">☁ 管理</button>
        </div>
        <div class="tac-actions">
          ${hasRun ? '<button type="button" class="cm-btn" onclick="location.hash=\'#/battle\'">▶ 继续战棋</button>' : '<button type="button" class="cm-btn" onclick="startNewRun()">▶ 开始战棋</button>'}
          <button type="button" class="cm-btn ghost" onclick="confirmNew()">🆕 新的开始</button>
          <button type="button" class="cm-btn ghost" onclick="cloudUpload()">☁ 手动更新云存档</button>
        </div>
        <div class="tac-actions" style="margin-top:8px">
          <button type="button" class="cm-btn ghost" onclick="location.hash='#/box'">🎒 宝可梦仓库</button>
          <button type="button" class="cm-btn ghost" onclick="location.hash='#/rank'">🏆 玩家排行榜</button>
        </div>
        <div class="tac-note">当前出战队伍：${S.team.map(id => esc(SPECIES_BY_ID[id].zh)).join(" / ")}（到仓库可调整，最多 3 只）。</div>
      </div>
      <div class="tac-block">
        <h2>战棋规则速览</h2>
        <div class="mv-desc" style="font-size:13px">
          · 8×8 棋盘，我方回合可移动一次并攻击一次，之后轮到敌方 AI。<br>
          · <b>近战 / 远程</b>按原版招式「是否接触」判定：接触射程 1，非接触射程 2。<br>
          · <b>敌方全体</b>→ 目标格十字 5 格（仅敌方）；<b>场上全体</b>→ 目标格九宫格（不分敌我，自身免疫）。<br>
          · <b>移动力</b>按速度种族值：≥100 → 4，&lt;50 → 2，其余 → 3。<br>
          · 地形：草丛受伤 -20%，浅水移动消耗 +1，岩障不可通行，熔岩回合末 -5 HP。<br>
          · 3 层 × 4 战（每第 4 战首领），胜后三选一奖励并收录新宝可梦。
        </div>
      </div>
    </div>`;
}
window.confirmNew = function () {
  showPopup(`
    <h2>🆕 新的开始</h2>
    <div class="mv-desc">将重置当前战局与队伍进度（胜场、仓库宝可梦与排行榜成绩保留）。确认开始新的征程？</div>
    <div class="tac-actions" style="margin-top:14px">
      <button class="cm-btn" onclick="hidePopup();startNewRun()">确认，新的开始</button>
      <button class="cm-btn ghost" onclick="hidePopup()">取消</button>
    </div>`);
};
window.startNewRun = function () {
  S.run = { floor: 1, battle: 1, seed: Math.floor(Math.random() * 20), teamHeal: false, teamBonus: 0 };
  setupBattle();
  saveLocal();
  location.hash = "#/battle";
};
function renderBattle() {
  navActive("home");
  const r = run();
  if (!r) { location.hash = "#/"; return; }
  const sel = r.units.find(u => u.uid === selUid);
  const tpl = r.terrain;
  let board = "";
  for (let y = 0; y < SIZE; y++) for (let x = 0; x < SIZE; x++) {
    const k = x + "," + y, u = unitAt(x, y), ter = TERRAIN[tpl[y][x]];
    const cls = ["tac-tile", tpl[y][x]];
    if (u) cls.push("unit", u.side);
    if (sel && sel.uid === u && u.uid === selUid) cls.push("sel");
    else if (moveMap[k] != null) cls.push("move");
    else if (atkSet.has(k)) cls.push("atk");
    if (u && u.acted) cls.push("tac-acted");
    const hpPct = u ? Math.round(u.hp / u.maxHp * 100) : 0;
    const hpCls = hpPct <= 25 ? "crit" : hpPct <= 50 ? "low" : "";
    board += `<div class="${cls.join(" ")}" onclick="tacTileClick(${x},${y})" title="(${x + 1},${y + 1}) ${ter.name}${u ? " · " + esc(attName(u)) + " HP " + u.hp + "/" + u.maxHp : ""}">
      ${u ? spriteCanvas("front", u.spId) + `<span class="tac-flag">${u.side === "player" ? "我" : "敌"}</span><div class="tac-hp"><i class="${hpCls}" style="width:${hpPct}%"></i></div>` : ""}
    </div>`;
  }
  const moves = sel && sel.side === "player" && !sel.acted ? sel.moves.map(mid => {
    const mi = moveInfo(mid);
    return `<button type="button" class="tac-move${selMove === mid ? " on" : ""}" onclick="tacPickMove(${mid})">
      ${esc(mi.zh)} <small>${esc(TYPE_BY_ID[mi.type] ? TYPE_BY_ID[mi.type].zh : "?")} · 威力${mi.power || "—"} · ${mi.contact ? "近战1" : "远程2"}${mi.area === "cross" ? " · 十字" : mi.area === "3x3" ? " · 九宫格" : ""}</small>
    </button>`;
  }).join("") : "";
  const team = alive("player").concat(r.units.filter(u => u.side === "player" && u.hp <= 0));
  app.innerHTML = `
    <div class="tac-head">
      <div class="tac-chips">
        <span class="tac-chip">第 ${r.floor} 层 · 第 ${r.battle} 战${r.battle === 4 ? " · 首领" : ""}</span>
        <span class="tac-chip ${r.phase === "player" ? "turn-player" : "turn-enemy"}">第 ${r.turn} 回合 · ${r.phase === "player" ? "我方阶段" : "敌方阶段"}</span>
        <span class="tac-chip">我方 ${alive("player").length} / 敌方 ${alive("enemy").length}</span>
      </div>
      <div class="tac-chips">
        <button type="button" class="cm-btn mini ghost" onclick="location.hash='#/'">🏠 返回</button>
        <button type="button" class="cm-btn mini" ${r.phase === "player" && !busy ? "" : "disabled"} onclick="tacEndTurn()">结束回合 ⏭</button>
      </div>
    </div>
    <div class="tac-board-wrap"><div class="tac-board">${board}</div></div>
    <div class="tac-legend">
      <span><i class="tac-sw" style="background:#9ec98a"></i>平地</span>
      <span><i class="tac-sw" style="background:#5fae5b"></i>草丛 -20%伤</span>
      <span><i class="tac-sw" style="background:#6aa9e0"></i>浅水 耗2</span>
      <span><i class="tac-sw" style="background:#8e98a4"></i>岩障 不可通行</span>
      <span><i class="tac-sw" style="background:#e07a45"></i>熔岩 回合末-5</span>
    </div>
    <div class="tac-team">${team.map(u => {
      const pct = Math.round(u.hp / u.maxHp * 100);
      return `<div class="tac-unit${u.uid === selUid ? " on" : ""}${u.hp <= 0 ? " dead" : ""}" onclick="tacTileClick(${u.x},${u.y})">
        ${spriteCanvas("icon", u.spId)}<div style="flex:1"><div class="nm">${esc(attName(u))} <span class="muted">Lv.${u.level}</span></div>
        <div class="small muted">${u.hp}/${u.maxHp} · 移动${movePoints(SPECIES_BY_ID[u.spId])}</div>
        <div class="hp-mini"><i style="width:${pct}%"></i></div></div></div>`;
    }).join("")}</div>
    <div class="tac-panel">
      <div class="tac-panel-title">
        <span>${sel && sel.side === "player" ? `${esc(attName(sel))} · ${sel.moved ? "已移动" : "可移动"} / ${sel.acted ? "已行动" : "可攻击"}` : "点选我方宝可梦开始行动"}</span>
        ${sel && sel.side === "player" && !sel.acted ? '<button type="button" class="cm-btn mini ghost" onclick="tacWait()">待机</button>' : ""}
      </div>
      <div class="tac-moves">${moves || '<span class="muted small">选中未行动的我方单位后可查看招式</span>'}</div>
    </div>
    <div class="tac-panel">
      <div class="tac-panel-title">战斗日志</div>
      <div class="tac-log" id="tac-log">${r.log.map(l => "<div>" + l + "</div>").join("")}</div>
    </div>`;
  const lg = $("#tac-log");
  if (lg) lg.scrollTop = lg.scrollHeight;
  mountSprites(app);
}

/* ---------------- 宝可梦仓库 ---------------- */
window.tacBoxDetail = function (id) {
  const sp = SPECIES_BY_ID[id], owned = S.box.includes(id), inTeam = S.team.includes(id);
  const moves = speciesMoves(sp, 5).map(mid => {
    const mi = moveInfo(mid);
    return `<div class="detail-move"><b>${esc(mi.zh)}</b> ${pill(mi.type)}
      <span class="muted">威力 ${mi.power || "—"} · ${mi.contact ? "接触/近战1" : "非接触/远程2"} · ${mi.area === "cross" ? "敌方十字" : mi.area === "3x3" ? "场上九宫格" : mi.area === "self" ? "自身" : "单体"}</span></div>`;
  }).join("");
  showPopup(`
    <h2>#${String(sp.dex).padStart(3, "0")} ${esc(sp.zh)}</h2>
    <div class="tac-detail">
      ${spriteCanvas("front", sp.id)}
      <div>${pills(sp.types)} <span class="tac-badge">移动力 ${movePoints(sp)}（速度 ${sp.stats.spe}）</span></div>
      <div class="tac-stats">
        <div>HP<b>${sp.stats.hp}</b></div><div>攻击<b>${sp.stats.atk}</b></div><div>防御<b>${sp.stats.def}</b></div>
        <div>特攻<b>${sp.stats.spa}</b></div><div>特防<b>${sp.stats.spd}</b></div><div>速度<b>${sp.stats.spe}</b></div>
      </div>
      ${owned ? `<div style="width:100%;text-align:left"><b>战棋可用招式（Lv.5）</b><div class="tac-movelist">${moves}</div></div>`
        : '<div class="mv-desc">尚未收录。在战棋中击败该宝可梦或选择战后奖励即可加入仓库。</div>'}
      ${owned ? `<div class="tac-actions" style="width:100%;margin-top:10px">
        <button class="cm-btn" onclick="tacToggleTeam(${id})">${inTeam ? "➖ 移出出战队伍" : "➕ 编入出战队伍"}</button>
      </div>` : ""}
    </div>`);
};
window.tacToggleTeam = function (id) {
  const i = S.team.indexOf(id);
  if (i >= 0) {
    if (S.team.length <= 1) { toast("至少保留 1 只出战宝可梦", "err"); return; }
    S.team.splice(i, 1);
  } else {
    if (S.team.length >= 3) { toast("出战队伍最多 3 只，请先移出一只", "err"); return; }
    S.team.push(id);
  }
  saveLocal();
  hidePopup();
  renderBox();
  toast("出战队伍已更新", "ok");
};
function renderBox() {
  navActive("box");
  app.innerHTML = `
    <div class="box-head">
      <div><div class="page-title">宝可梦仓库</div>
      <div class="page-sub">已收录 ${S.box.length} / 28 种（火红物语图鉴 #001–#028）。点卡片查看详情，可编入最多 3 只出战队伍。</div></div>
      <div class="tac-chips">
        <button type="button" class="cm-btn ghost" onclick="location.hash='#/'">🏠 开始界面</button>
        <button type="button" class="cm-btn" onclick="cloudUpload()">☁ 更新云存档</button>
      </div>
    </div>
    <div class="tac-card-grid">${POKEMON.map(sp => {
      const owned = S.box.includes(sp.id), inTeam = S.team.includes(sp.id);
      return `<div class="mon-card${owned ? "" : " locked"}${inTeam ? " in-team" : ""}" onclick="tacBoxDetail(${sp.id})">
        ${inTeam ? '<span class="pill small" style="background:#ee1515;position:absolute;top:4px;right:4px">出战</span>' : ""}
        <div class="no">#${String(sp.dex).padStart(3, "0")}</div>
        ${spriteCanvas("icon", sp.id)}
        <div class="nm">${esc(sp.zh)}</div>
        <div class="types">${pills(sp.types)}</div>
        <div class="mvtag">移动力 <b>${movePoints(sp)}</b> · ${owned ? "已收录" : "未收录"}</div>
      </div>`;
    }).join("")}</div>`;
  mountSprites(app);
}

/* ---------------- 路由 ---------------- */
function route() {
  const h = location.hash || "#/";
  if (h === "#/box") renderBox();
  else if (h === "#/rank") renderRank();
  else if (h === "#/battle") renderBattle();
  else {
    cloudSupported().then(() => renderHome());
  }
}
window.addEventListener("hashchange", route);
loadLocal();
cloudSupported();
route();
})();
