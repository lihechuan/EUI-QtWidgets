param(
    [string]$Stage = 'after',
    [string]$Filter = '',
    [string]$Target = 'progress_family_parity',
    [int[]]$QtVersions = @(5, 6),
    [string[]]$Scales = @('1', '1.25', '1.5', '2')
)

$ErrorActionPreference = 'Stop'
$repository = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$entries = @()
$failed = $false
foreach ($version in $QtVersions) {
    $sdk = if ($version -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' }
        else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    $env:PATH = "$sdk/bin;" + $env:PATH
    $env:QT_PLUGIN_PATH = "$sdk/plugins"
    $env:QT_QPA_PLATFORM = 'offscreen'
    $env:QT_QUICK_BACKEND = 'software'
    $env:QT_FONT_DPI = '96'
    $env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
    $env:QT_FORCE_STDERR_LOGGING = '1'
    foreach ($scale in $Scales) {
        $env:QT_SCALE_FACTOR = $scale
        $destination = Join-Path $repository "build/progress-family-$Stage/qt$version-dpr$scale"
        $log = Join-Path $repository "build/progress-family-$Stage-qt$version-dpr$scale.log"
        $executable = Join-Path $repository "build/progress-family-qt$version/$Target.exe"
        $arguments = @("D:/code/EUI/build/doc-refresh/qt$version/bin", $destination)
        if ($Filter) { $arguments += $Filter }
        & $executable @arguments > $log 2>&1
        $result = $LASTEXITCODE
        $failed = $failed -or $result -ne 0
        $entries += [pscustomobject]@{ qt = $version; dpr = $scale; exitCode = $result; log = $log; report = "$destination/report.json" }
        Write-Output "Qt$version DPR=$scale exit=$result"
    }
}
$entries | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repository "build/progress-family-$Stage-matrix.json")
if ($failed) { exit 1 }
