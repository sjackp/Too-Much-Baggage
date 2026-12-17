# Builds and runs the offline checks. Pass a vodka.exe to check its GameInput reader too.
param([string]$Tools = (Join-Path $PSScriptRoot '..\..\tools'), [string]$Runner)
$ErrorActionPreference = 'Stop'
$out = New-Item -ItemType Directory -Force -Path (Join-Path $PSScriptRoot '..\build')
$env:ZIG_LOCAL_CACHE_DIR = Join-Path $out.FullName 'zig-cache'
$mh = Join-Path $Tools 'minhook-v1.3.3'
& (Join-Path $Tools 'zig-0.17.1\zig-x86_64-windows-0.17.1\zig.exe') c++ -target x86_64-windows-gnu -std=c++17 -O1 -UNDEBUG -Wall -Wextra -DVICEHOOK_BUILDING `
    -I (Join-Path $mh 'include') -I (Join-Path $Tools 'ViceHook-0.3.2\SDK\inc') (Join-Path $PSScriptRoot 'selector.cpp') `
    (Get-ChildItem (Join-Path $out 'buffer.obj'),(Join-Path $out 'hook.obj'),(Join-Path $out 'trampoline.obj'),(Join-Path $out 'hde64.obj')) -luser32 -o (Join-Path $out 'checks.exe')
if ($LASTEXITCODE -ne 0) { throw 'checks build failed' }
if ($Runner) { & (Join-Path $out 'checks.exe') $Runner } else { & (Join-Path $out 'checks.exe') }
if ($LASTEXITCODE -ne 0) { throw 'checks failed' }
