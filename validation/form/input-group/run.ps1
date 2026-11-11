param(
    [string]$Phase = 'baseline',
    [string]$BuildPrefix = 'input-group-before',
    [string]$Target = 'input_group_behavior',
    [string]$Filter = '',
    [int[]]$Qt = @(5, 6),
    [string[]]$Dpr = @('1', '1.25', '1.5', '2')
)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../../..'))
$results = @()
foreach ($major in $Qt) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    foreach ($scale in $Dpr) {
        $stem = "input-group-$Phase-qt$major-dpr$scale"
        $output = Join-Path $repo "build/$stem"
        $start = [Diagnostics.ProcessStartInfo]::new((Join-Path $repo "build/$BuildPrefix-qt$major/$Target.exe"))
        $start.UseShellExecute = $false
        $start.CreateNoWindow = $true
        $start.RedirectStandardOutput = $true
        $start.RedirectStandardError = $true
        foreach ($argument in "D:/code/EUI/build/doc-refresh/qt$major/bin", $output) { $start.ArgumentList.Add($argument) }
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
        $path = Join-Path $output 'report.json'
        $report = if (Test-Path -LiteralPath $path) { Get-Content -Raw -LiteralPath $path | ConvertFrom-Json } else { $null }
        $results += [pscustomobject]@{ qt=$major; qtVersion=$report.qtVersion; expectedDpr=[double]$scale; observedDpr=$report.dpr; total=$report.total; failures=$report.failures; exitCode=$process.ExitCode; reportExists=[bool]$report; report=$path }
        Write-Output ("Qt{0} DPR={1}: {2}/{3}, exit {4}" -f $major, $scale, ($report.total - $report.failures), $report.total, $process.ExitCode)
        $results | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/input-group-$Phase-matrix.json")
        @($results | Where-Object qt -EQ $major) | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/input-group-$Phase-qt$major-matrix.json")
    }
}
if (@($results | Where-Object { -not $_.reportExists -or $_.total -lt 1 -or $_.failures -gt 0 -or $_.observedDpr -ne $_.expectedDpr -or $_.exitCode -ne 0 }).Count) { exit 1 }
exit 0
