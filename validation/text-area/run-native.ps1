param(
    [string]$Phase = 'formal',
    [string]$Target = 'text_area_native_focus',
    [int[]]$Qt = @(5, 6),
    [switch]$RawActivation
)

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$results = @()
foreach ($major in $Qt) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    $output = Join-Path $repo "build/text-area-native-focus-$Phase-qt$major.json"
    $start = [Diagnostics.ProcessStartInfo]::new('python')
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    foreach ($argument in (Join-Path $PSScriptRoot 'run-native.py'), (Join-Path $repo "build/text-area-qt$major/$Target.exe"), $output) {
        $start.ArgumentList.Add($argument)
    }
    $start.Environment['PATH'] = "$sdk/bin;$env:PATH"
    $start.Environment['QT_PLUGIN_PATH'] = "$sdk/plugins"
    $start.Environment['QT_FONT_DPI'] = '96'
    $start.Environment['QT_SCALE_FACTOR'] = '1'
    if ($RawActivation) { $start.Environment['EUI_TOOLTIP_RAW_ACTIVATION'] = '1' }
    $process = [Diagnostics.Process]::Start($start)
    $stdout = $process.StandardOutput.ReadToEndAsync()
    $stderr = $process.StandardError.ReadToEndAsync()
    $process.WaitForExit()
    [IO.File]::WriteAllText("$output.log", $stdout.Result + $stderr.Result)
    $report = Get-Content -Raw -LiteralPath $output | ConvertFrom-Json
    $launcher = Get-Content -Raw -LiteralPath "$output.launcher.json" | ConvertFrom-Json
    $results += [pscustomobject]@{
        qtVersion = $report.qtVersion
        total = $report.total
        failures = $report.failures
        foregroundUnchanged = $launcher.foregroundUnchanged
        exitCode = $process.ExitCode
        report = $output
    }
    Write-Output ("Qt{0} native: {1}/{2}, foreground unchanged {3}, exit {4}" -f $major,
        ($report.total - $report.failures), $report.total, $launcher.foregroundUnchanged, $process.ExitCode)
    $results | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/text-area-native-focus-$Phase-matrix.json")
}
if (@($results | Where-Object { $_.failures -gt 0 -or -not $_.foregroundUnchanged -or $_.exitCode -ne 0 }).Count -gt 0) { exit 1 }
