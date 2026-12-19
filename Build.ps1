param([string]$Tools = (Join-Path $PSScriptRoot '..\..\tools'), [switch]$Trace)
$ErrorActionPreference = 'Stop'
$zig = Join-Path $Tools 'zig-0.17.1\zig-x86_64-windows-0.17.1\zig.exe'
$sdk = Join-Path $Tools 'ViceHook-0.3.2\SDK'
$build = New-Item -ItemType Directory -Force -Path (Join-Path $PSScriptRoot 'build')
$env:ZIG_LOCAL_CACHE_DIR = Join-Path $build.FullName 'zig-cache'
$output = Join-Path $build.FullName $(if ($Trace) { 'StashBag-trace.asi' } else { 'StashBag.asi' })
$defines = @(if ($Trace) { '-DSTASHBAG_TRACE_OUTFIT'; '-DWARDROBE_TRACE' })
$mh = Join-Path $Tools 'minhook-v1.3.3'
$objects = foreach ($unit in 'buffer','hook','trampoline','hde/hde64') {
    $obj = Join-Path $build.FullName ((Split-Path $unit -Leaf) + '.obj')
    & $zig cc -target x86_64-windows-gnu -O2 -c (Join-Path $mh "src/$unit.c") -o $obj
    if ($LASTEXITCODE -ne 0) { throw 'MinHook build failed' }
    $obj
}
& $zig c++ -target x86_64-windows-gnu -std=c++17 -shared -O2 -Wall -Wextra -Werror @defines `
    -I (Join-Path $mh 'include') @objects -I (Join-Path $sdk 'inc') (Join-Path $PSScriptRoot 'src\StashBag.cpp') `
    (Join-Path $sdk 'lib\ViceHook.lib') -luser32 -o $output
if ($LASTEXITCODE -ne 0) { throw 'Stash Bag build failed' }
& (Join-Path $PSScriptRoot 'Rows.ps1') -Destination (Join-Path $build.FullName 'StashBagUI')
Get-FileHash -LiteralPath $output

