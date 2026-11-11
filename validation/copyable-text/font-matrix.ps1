param(
    [string]$Phase = 'font-bounds',
    [string[]]$Targets = @('copyable_text_parity', 'copyable_text_raw_bounds')
)

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$results = @()
foreach ($major in 5, 6) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    foreach ($scale in '1', '1.25', '1.5', '2') {
        foreach ($family in 'Microsoft YaHei UI', 'Arial', 'Segoe UI', 'Times New Roman') {
            foreach ($size in 8, 14, 26) {
                foreach ($target in $Targets) {
                    $stem = "copyable-text-$Phase-qt$major-dpr$scale-$($family.Replace(' ', '_'))-$size-$target"
                    $output = Join-Path $repo "build/$stem"
                    $start = [Diagnostics.ProcessStartInfo]::new((Join-Path $repo "build/copyable-text-qt$major/$target.exe"))
                    $start.UseShellExecute = $false
                    $start.CreateNoWindow = $true
                    $start.RedirectStandardOutput = $true
                    $start.RedirectStandardError = $true
                    foreach ($argument in "D:/code/EUI/build/doc-refresh/qt$major/bin", $output, 'images', 'italic-set', $family, $size.ToString()) {
                        $start.ArgumentList.Add($argument)
                    }
                    $start.Environment['PATH'] = "$sdk/bin;$env:PATH"
                    $start.Environment['QT_PLUGIN_PATH'] = "$sdk/plugins"
                    $start.Environment['QT_QPA_PLATFORM'] = 'offscreen'
                    $start.Environment['QT_QPA_FONTDIR'] = "$env:WINDIR/Fonts"
                    $start.Environment['QT_FONT_DPI'] = '96'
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
                    $results += [pscustomobject]@{
                        qtVersion = $report.qtVersion
                        target = $target
                        family = $family
                        fontSize = $size
                        expectedDpr = [double]::Parse($scale, [Globalization.CultureInfo]::InvariantCulture)
                        observedDpr = $report.dpr
                        images = $report.images.Count
                        failures = @($report.images | Where-Object { -not $_.passed })
                        exitCode = $process.ExitCode
                        report = (Join-Path $output 'report.json')
                    }
                }
            }
        }
        $results | ConvertTo-Json -Depth 12 | Set-Content -LiteralPath (Join-Path $repo "build/copyable-text-$Phase-matrix.json")
        Write-Output "Completed Qt$major DPR=$scale font matrix"
    }
}
if (@($results | Where-Object { $_.failures.Count -gt 0 -or $_.observedDpr -ne $_.expectedDpr -or $_.exitCode -ne 0 }).Count -gt 0) { exit 1 }
