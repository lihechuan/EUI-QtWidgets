param(
    [string]$Stage = 'formal',
    [ValidateSet('tour_notify_parity', 'tour_notify_candidate')]
    [string]$Target = 'tour_notify_parity',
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
    $env:QT_QUICK_BACKEND = 'software'
    $env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
    $env:QT_FORCE_STDERR_LOGGING = '1'
    $env:QT_FONT_DPI = '96'
    $env:QT_SCALE_FACTOR = '1'
    $report = Join-Path $repository "build/tour-notify-$Stage-qt$version.json"
    $log = Join-Path $repository "build/tour-notify-$Stage-qt$version.log"
    $folder = if ($Target -eq 'tour_notify_candidate') { "tour-notify-qt$version" } else { "tour-qt$version" }
    $executable = Join-Path $repository "build/$folder/$Target.exe"
    $startedAt = Get-Date
    & $executable "D:/code/EUI/build/doc-refresh/qt$version/bin" $report > $log 2>&1
    $result = $LASTEXITCODE
    $passed = $false
    $total = 0
    $failures = -1
    if ((Test-Path -LiteralPath $report) -and (Get-Item -LiteralPath $report).LastWriteTime -ge $startedAt) {
        $data = Get-Content -Raw -LiteralPath $report | ConvertFrom-Json
        $total = $data.total
        $failures = $data.failures
        $bad = @($data.samples | Where-Object { $_.matched -isnot [bool] -or -not $_.matched })
        $passed = $result -eq 0 -and $failures -eq 0 -and $total -eq 38 -and @($data.samples).Count -eq $total -and @($data.metadata).Count -eq 28 -and $bad.Count -eq 0
    }
    $failed = $failed -or -not $passed
    $entries += [pscustomobject]@{ qt = $version; exitCode = $result; total = $total; failures = $failures;
        passed = $passed; executableSha256 = (Get-FileHash -LiteralPath $executable -Algorithm SHA256).Hash; report = $report; log = $log }
    Write-Output "Qt$version exit=$result total=$total failures=$failures pass=$passed"
}
$entries | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repository "build/tour-notify-$Stage-matrix.json")
if ($failed) { exit 1 }
