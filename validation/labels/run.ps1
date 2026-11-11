param(
    [string]$Phase = 'baseline',
    [string]$Target = 'labels_parity',
    [string]$BuildPrefix = 'labels',
    [string]$Filter = '',
    [int[]]$Qt = @(5, 6),
    [string[]]$Dpr = @('1', '1.25', '1.5', '2')
)

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$results = @()
foreach ($major in $Qt) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    foreach ($scale in $Dpr) {
        $stem = "labels-$Phase-qt$major-dpr$scale"
        $output = Join-Path $repo "build/$stem"
        $start = [Diagnostics.ProcessStartInfo]::new((Join-Path $repo "build/$BuildPrefix-qt$major/$Target.exe"))
        $start.UseShellExecute = $false
        $start.CreateNoWindow = $true
        $start.RedirectStandardOutput = $true
        $start.RedirectStandardError = $true
        foreach ($argument in "D:/code/EUI/build/doc-refresh/qt$major/bin", $output) {
            $start.ArgumentList.Add($argument)
        }
        if ($Filter) { $start.ArgumentList.Add($Filter) }
        $start.Environment['PATH'] = "$sdk/bin;$env:PATH"
        $start.Environment['QT_PLUGIN_PATH'] = "$sdk/plugins"
        $start.Environment['QT_QPA_PLATFORM'] = 'offscreen'
        $start.Environment['QT_QPA_FONTDIR'] = "$env:WINDIR/Fonts"
        $start.Environment['QT_FONT_DPI'] = '96'
        $start.Environment['QT_SCALE_FACTOR'] = $scale
        $start.Environment['QT_QUICK_BACKEND'] = 'software'
        $start.Environment['QT_QUICK_CONTROLS_STYLE'] = 'Basic'
        $start.Environment['QV4_FORCE_INTERPRETER'] = '1'
        $start.Environment['QT_FORCE_STDERR_LOGGING'] = '1'
        $process = [Diagnostics.Process]::Start($start)
        $stdout = $process.StandardOutput.ReadToEndAsync()
        $stderr = $process.StandardError.ReadToEndAsync()
        $process.WaitForExit()
        [IO.File]::WriteAllText((Join-Path $repo "build/$stem.log"), $stdout.Result + $stderr.Result)
        $reportPath = Join-Path $output 'report.json'
        $report = if (Test-Path -LiteralPath $reportPath) { Get-Content -Raw -LiteralPath $reportPath | ConvertFrom-Json } else { $null }
        $results += [pscustomobject]@{
            qt = $major
            qtVersion = $report.qtVersion
            expectedDpr = [double]::Parse($scale, [Globalization.CultureInfo]::InvariantCulture)
            observedDpr = $report.dpr
            total = $report.total
            failures = $report.failures
            failedStates = @($report.samples | Where-Object { $_ -and $_.PSObject.Properties['statePassed'] -and -not $_.statePassed }).Count
            exitCode = $process.ExitCode
            reportExists = [bool]$report
            report = $reportPath
        }
        Write-Output ("Qt{0} DPR={1}: {2}/{3}, state failures {4}, exit {5}" -f $major, $report.dpr,
            ($report.total - $report.failures), $report.total, $results[-1].failedStates, $process.ExitCode)
        $results | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/labels-$Phase-matrix.json")
        @($results | Where-Object { $_.qt -eq $major }) | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/labels-$Phase-qt$major-matrix.json")
    }
}
if (@($results | Where-Object { -not $_.reportExists -or $_.total -lt 1 -or $_.failures -gt 0 -or $_.observedDpr -ne $_.expectedDpr -or $_.exitCode -ne 0 }).Count -gt 0) { exit 1 }
exit 0
