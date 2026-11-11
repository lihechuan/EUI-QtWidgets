param(
    [string]$Stage = 'final',
    [string]$Target = 'org_chart_safety_parity',
    [int[]]$QtVersions = @(5, 6)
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
    $env:QT_FONT_DPI = '96'
    $env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
    $env:QT_SCALE_FACTOR = '1'
    $env:QT_FORCE_STDERR_LOGGING = '1'
    foreach ($mode in @('factory-delete','factory-reenter','factory-throw','click-delete','click-reenter','model-delete',
        'selection-delete','toggle-delete','wheel-delete','wheel-reenter','wheel-cancel','wheel-frame-delete',
        'wheel-opacity-state-owner','wheel-opacity-value-owner','wheel-opacity-state-nextbar','wheel-opacity-value-nextbar',
        'handle-delete','handle-owner-delete','handle-repeat')) {
        $stem = Join-Path $repository "build/org-chart-safety-$Stage-$mode-qt$version"
        $executable = Join-Path $repository "build/org-chart-qt$version/$Target.exe"
        & $executable $mode "$stem.json" > "$stem.log" 2>&1
        $result = $LASTEXITCODE
        $passed = $false
        if ($result -eq 0 -and (Test-Path -LiteralPath "$stem.json")) {
            $report = Get-Content -Raw -LiteralPath "$stem.json" | ConvertFrom-Json
            $passed = $report.passed -is [bool] -and $report.passed
        }
        $failed = $failed -or -not $passed
        $entries += [pscustomobject]@{ qt = $version; mode = $mode; exitCode = $result; passed = $passed; report = "$stem.json"; log = "$stem.log" }
        Write-Output "Qt$version $mode exit=$result pass=$passed"
    }
}
$entries | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $repository "build/org-chart-safety-$Stage-matrix.json")
if ($failed) { exit 1 }
