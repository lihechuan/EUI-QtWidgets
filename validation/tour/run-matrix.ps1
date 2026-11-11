param(
    [string]$Stage = 'after',
    [string]$Filter = '',
    [string]$Target = 'tour_parity',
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
    $env:QT_QUICK_CONTROLS_STYLE = 'Basic'
    $env:QT_FONT_DPI = '96'
    $env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
    $env:QT_FORCE_STDERR_LOGGING = '1'
    foreach ($scale in $Scales) {
        $env:QT_SCALE_FACTOR = $scale
        $destination = Join-Path $repository "build/tour-$Stage/qt$version-dpr$scale"
        $log = Join-Path $repository "build/tour-$Stage-qt$version-dpr$scale.log"
        $executable = Join-Path $repository "build/tour-qt$version/$Target.exe"
        $arguments = @("D:/code/EUI/build/doc-refresh/qt$version/bin", $destination)
        if ($Filter) { $arguments += $Filter }
        $startedAt = Get-Date
        & $executable @arguments > $log 2>&1
        $result = $LASTEXITCODE
        $passed = $false
        $total = 0
        if ((Test-Path -LiteralPath "$destination/report.json") -and (Get-Item -LiteralPath "$destination/report.json").LastWriteTime -ge $startedAt) {
            $report = Get-Content -Raw -LiteralPath "$destination/report.json" | ConvertFrom-Json
            $total = $report.total
            $badSamples = @($report.samples | Where-Object { $_.matched -isnot [bool] -or -not $_.matched -or $_.differentPixels -ne 0 -or $_.maxDelta -ne 0 })
            $passed = $result -eq 0 -and $report.failures -eq 0 -and $total -gt 0 -and @($report.samples).Count -eq $total -and $badSamples.Count -eq 0
            if (-not $Filter) { $passed = $passed -and $total -eq 140 }
        }
        $failed = $failed -or -not $passed
        $entries += [pscustomobject]@{ qt = $version; dpr = $scale; target = $Target; exitCode = $result; total = $total; passed = $passed;
            executableSha256 = (Get-FileHash -LiteralPath $executable -Algorithm SHA256).Hash; log = $log; report = "$destination/report.json" }
        Write-Output "Qt$version DPR=$scale exit=$result total=$total pass=$passed"
    }
}
$entries | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repository "build/tour-$Stage-matrix.json")
if ($failed) { exit 1 }
