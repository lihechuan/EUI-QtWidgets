param(
    [string]$Phase = 'final',
    [ValidateSet('media_player_parity', 'media_player_candidate', 'baseline')]
    [string]$Target = 'media_player_parity'
)

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$results = @()
foreach ($major in 5, 6) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    foreach ($scale in '1', '1.25', '1.5', '2') {
        $stem = "media-player-$Phase-qt$major-dpr$scale"
        $output = Join-Path $repo "build/$stem"
        $executable = if ($Target -eq 'baseline') { Join-Path $repo "build/media-player-baseline-qt$major.exe" } else { Join-Path $repo "build/media-player-qt$major/$Target.exe" }
        $start = [Diagnostics.ProcessStartInfo]::new($executable)
        $start.UseShellExecute = $false
        $start.CreateNoWindow = $true
        $start.RedirectStandardOutput = $true
        $start.RedirectStandardError = $true
        $start.ArgumentList.Add("D:/code/EUI/build/doc-refresh/qt$major/bin")
        $start.ArgumentList.Add($output)
        $start.Environment['PATH'] = "$sdk/bin;$env:PATH"
        $start.Environment['QT_PLUGIN_PATH'] = "$sdk/plugins"
        $start.Environment['QT_QPA_PLATFORM'] = 'offscreen'
        $start.Environment['QT_FONT_DPI'] = '96'
        $start.Environment['QT_QPA_FONTDIR'] = "$env:WINDIR/Fonts"
        $start.Environment['QT_SCALE_FACTOR'] = $scale
        $start.Environment['QT_QUICK_BACKEND'] = 'software'
        $start.Environment['QT_QUICK_CONTROLS_STYLE'] = 'Basic'
        $start.Environment['QT_FORCE_STDERR_LOGGING'] = '1'
        $process = [Diagnostics.Process]::Start($start)
        $stdout = $process.StandardOutput.ReadToEndAsync()
        $stderr = $process.StandardError.ReadToEndAsync()
        $process.WaitForExit()
        [IO.File]::WriteAllText((Join-Path $repo "build/$stem.log"), $stdout.Result + $stderr.Result)
        $report = Get-Content -Raw -LiteralPath (Join-Path $output 'report.json') | ConvertFrom-Json
        $result = [ordered]@{
            qtVersion = $report.qtVersion
            expectedDpr = [double]::Parse($scale, [Globalization.CultureInfo]::InvariantCulture)
            observedDpr = $report.dpr
            images = $report.images.Count
            failedImages = @($report.images | Where-Object { -not $_.passed }).Count
            behavior = $report.checks.Count
            failedBehavior = @($report.checks | Where-Object { -not $_.passed }).Count
            exitCode = $process.ExitCode
            report = (Join-Path $output 'report.json')
        }
        $results += $result
        Write-Output ("Qt{0} DPR={1}: images {2}/{3}, behavior {4}/{5}, exit {6}" -f $major, $report.dpr,
            ($result.images - $result.failedImages), $result.images,
            ($result.behavior - $result.failedBehavior), $result.behavior, $result.exitCode)
    }
}
$results | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/media-player-$Phase-matrix.json")
if (@($results | Where-Object { $_.failedImages -gt 0 -or $_.failedBehavior -gt 0 -or $_.observedDpr -ne $_.expectedDpr }).Count -gt 0) {
    exit 1
}
