# 部署「宝可战棋」到独立 tactics-pages 分支 (不改动 CFRU-expansion 现有 gh-pages / Pages 源)
$ErrorActionPreference = "Continue"

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public class CredManTac {
  [DllImport("advapi32.dll", EntryPoint="CredReadW", CharSet=CharSet.Unicode)]
  public static extern bool CredRead(string target, int type, int flags, out IntPtr credPtr);
  [DllImport("advapi32.dll")]
  public static extern void CredFree(IntPtr cred);
  public static string ReadPass(string target) {
    IntPtr p;
    if (!CredRead(target, 1, 0, out p)) return null;
    int blobSize = Marshal.ReadInt32(p, 32);
    IntPtr blobPtr = Marshal.ReadIntPtr(p, 40);
    byte[] blob = new byte[blobSize];
    Marshal.Copy(blobPtr, blob, 0, blobSize);
    CredFree(p);
    return System.Text.Encoding.UTF8.GetString(blob);
  }
}
'@

$token = [CredManTac]::ReadPass("GitHub - https://api.github.com/Wuhealthy")
if (-not $token) { Write-Output "NO_TOKEN"; exit 1 }
Write-Output "GitHub token found in Windows Credential Manager"

$siteSrc = Split-Path -Parent $PSScriptRoot          # tactics/
$repoRoot = Split-Path -Parent $siteSrc              # CFRU-expansion/
$px = Join-Path $repoRoot "pokedex_site"
$deploy = Join-Path $env:TEMP "cfru-pokemon-tactics-deploy"
$branch = "tactics-pages"
$remote = "https://Wuhealthy:$token@github.com/Wuhealthy/CFRU-expansion.git"

if (-not (Test-Path (Join-Path $deploy ".git"))) {
  Write-Output "初始化部署仓库…"
  if (Test-Path $deploy) { Remove-Item -Recurse -Force $deploy }
  New-Item -ItemType Directory $deploy | Out-Null
  & $env:ComSpec /c "git -C `"$deploy`" init -q"
}
$fetched = $false; $noBranch = $false
for ($i = 1; $i -le 8; $i++) {
  & $env:ComSpec /c "git -C `"$deploy`" fetch -q $remote $branch 2>&1" | Out-Null
  if ($LASTEXITCODE -eq 0) { $fetched = $true; break }
  & $env:ComSpec /c "git ls-remote --exit-code $remote $branch 2>&1" | Out-Null
  if ($LASTEXITCODE -eq 2) { $noBranch = $true; break }
  Write-Output "== fetch 失败, 重试 $i =="
  Start-Sleep -Seconds 4
}
if ($fetched) { & $env:ComSpec /c "git -C `"$deploy`" checkout -q -f -B $branch FETCH_HEAD" }
elseif ($noBranch) { & $env:ComSpec /c "git -C `"$deploy`" checkout -q --orphan $branch" }
else { Write-Output "FETCH_FAILED"; exit 1 }

# 清空工作树后镜像同步站点文件
Get-ChildItem $deploy -Force | Where-Object { $_.Name -ne ".git" } | ForEach-Object { Remove-Item -LiteralPath $_.FullName -Recurse -Force }
New-Item -ItemType Directory (Join-Path $deploy "data") | Out-Null
New-Item -ItemType Directory (Join-Path $deploy "sprites") | Out-Null
Copy-Item (Join-Path $siteSrc "index.html"), (Join-Path $siteSrc "tactics.css"), (Join-Path $siteSrc "app.js") $deploy -Force
Copy-Item (Join-Path $px "style.css") (Join-Path $deploy "style.css") -Force
Copy-Item (Join-Path (Join-Path $px "data") "data.js") (Join-Path $deploy "data\data.js") -Force
# 前 28 号精灵图全部位于 bundle_0.js (SPRITE_CHUNK=64)
$pxSpr = Join-Path $px "sprites"
Copy-Item (Join-Path $pxSpr "bundle_0.js"), (Join-Path $pxSpr "manifest.json") (Join-Path $deploy "sprites") -Force

# 将源码里的相对引用改为部署根目录路径
$indexPath = Join-Path $deploy "index.html"
$html = [IO.File]::ReadAllText($indexPath)
$html = $html.Replace("../pokedex_site/style.css", "style.css").Replace("../pokedex_site/data/data.js", "data/data.js")
[IO.File]::WriteAllText($indexPath, $html, (New-Object Text.UTF8Encoding($false)))

& $env:ComSpec /c "git -C `"$deploy`" add -A"
$hasChanges = & $env:ComSpec /c "git -C `"$deploy`" status --porcelain"
if ($hasChanges) {
  & $env:ComSpec /c "git -C `"$deploy`" commit -qm ""宝可战棋站点更新 $(Get-Date -Format 'yyyy-MM-dd HH:mm')"""
  Write-Output "检测到站点更新, 已提交"
} else { Write-Output "站点无变化" }

$pushed = $false
for ($i = 1; $i -le 8; $i++) {
  Write-Output "== push 尝试 $i =="
  $out = & $env:ComSpec /c "git -C `"$deploy`" push $remote $branch 2>&1"
  if ($LASTEXITCODE -eq 0) { Write-Output "PUSH_OK"; $pushed = $true; break }
  $txt = ($out -join " ").Trim()
  Write-Output $txt.Substring(0, [Math]::Min(160, $txt.Length))
  Start-Sleep -Seconds 4
}
if (-not $pushed) { Write-Output "PUSH_FAILED"; exit 1 }
Write-Output "已推送到 $branch 分支。注意: GitHub Pages 每仓库仅一个源分支，本脚本不会改动现有 gh-pages 的 Pages 配置。"
