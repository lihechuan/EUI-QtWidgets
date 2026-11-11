param([string]$Phase = 'final')

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$video = Join-Path $repo 'build/media-player-colorbars.avi'
& python (Join-Path $PSScriptRoot 'make-video.py') $video
if ($LASTEXITCODE -ne 0) { throw 'AVI fixture generation failed.' }
$results = @()
foreach ($major in 5, 6) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    $wave = Join-Path $repo "build/media-player-$Phase-qt$major-dpr1/silence.wav"
    foreach ($scale in '1', '1.25', '1.5', '2') {
        $entry = [ordered]@{ qt = $major; dpr = $scale }
        foreach ($probe in 'duration', 'video') {
            $stem = "media-player-$Phase-$probe-qt$major-dpr$scale"
            $output = Join-Path $repo "build/$stem"
            New-Item -ItemType Directory -Path $output -Force | Out-Null
            $start = [Diagnostics.ProcessStartInfo]::new((Join-Path $repo "build/media-player-qt$major/media_player_$probe.exe"))
            $start.UseShellExecute = $false
            $start.CreateNoWindow = $true
            $start.RedirectStandardOutput = $true
            $start.RedirectStandardError = $true
            $start.ArgumentList.Add("D:/code/EUI/build/doc-refresh/qt$major/bin")
            $start.ArgumentList.Add($(if ($probe -eq 'duration') { $wave } else { $video }))
            $start.ArgumentList.Add($(if ($probe -eq 'duration') { Join-Path $output 'report.json' } else { $output }))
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
            $entry["${probe}ExitCode"] = $process.ExitCode
            $entry["${probe}Report"] = Join-Path $output 'report.json'
        }
        $results += $entry
        Write-Output "Qt$major DPR=${scale}: duration exit $($entry.durationExitCode), video exit $($entry.videoExitCode)"
    }
}
$results | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/media-player-$Phase-probes-matrix.json")
if (@($results | Where-Object { $_.durationExitCode -ne 0 -or $_.videoExitCode -ne 0 }).Count -gt 0) { exit 1 }
