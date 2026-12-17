param(
    [ValidateSet('Debug', 'Release', 'RelWithDebInfo')]
    [string]$Config = 'Release',
    [switch]$Reconfigure
)

$ErrorActionPreference = 'Stop'

$repoRoot = Split-Path -Parent $PSScriptRoot
$preset = 'windows-' + $Config.ToLowerInvariant()

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) {
    throw "vswhere.exe not found: $vswhere"
}
$vsPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vsPath) {
    throw 'Visual Studio with MSVC x64 toolchain was not found.'
}
$vcvars = Join-Path $vsPath 'VC\Auxiliary\Build\vcvars64.bat'
if (-not (Test-Path $vcvars)) {
    throw "vcvars64.bat not found: $vcvars"
}

$buildDir = Join-Path $repoRoot "out\build\$preset"
if ($Reconfigure -or -not (Test-Path (Join-Path $buildDir 'build.ninja'))) {
    & cmd /c "`"$vcvars`" && cmake --preset $preset"
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

& cmd /c "`"$vcvars`" && cmake --build --preset $preset --parallel"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Build finished: $repoRoot\Bin\$Config\QMacVisual.exe"
