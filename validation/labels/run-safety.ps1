param(
    [string]$Phase = 'formal',
    [string]$Target = 'labels_safety',
    [string]$BuildPrefix = 'labels',
    [int[]]$Qt = @(5, 6),
    [string[]]$Cases = @('label-direct-delete', 'label-mouse-delete', 'label-focus-delete', 'label-target-delete', 'label-notify-delete', 'label-notify-retarget', 'float-raised-delete', 'float-control-reentrant', 'float-target-delete', 'float-destroyed-retarget', 'float-clear-control', 'ifta-release-padding', 'ifta-padding-retarget', 'overflow-activated-delete', 'overflow-focus-delete', 'overflow-reparent', 'overflow-resize')
)

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$results = @()
foreach ($major in $Qt) {
    $sdk = if ($major -eq 5) { 'D:/application/qt/5.15.2/msvc2019_64' } else { 'D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64' }
    foreach ($case in $Cases) {
        $stem = "labels-safety-$Phase-qt$major-$case"
        $output = Join-Path $repo "build/$stem"
        $start = [Diagnostics.ProcessStartInfo]::new((Join-Path $repo "build/$BuildPrefix-qt$major/$Target.exe"))
        $start.UseShellExecute = $false
        $start.CreateNoWindow = $true
        $start.RedirectStandardOutput = $true
        $start.RedirectStandardError = $true
        $start.ArgumentList.Add($output)
        $start.ArgumentList.Add($case)
        $start.Environment['PATH'] = "$sdk/bin;$env:PATH"
        $start.Environment['QT_PLUGIN_PATH'] = "$sdk/plugins"
        $start.Environment['QT_QPA_PLATFORM'] = 'offscreen'
        $start.Environment['QT_QPA_FONTDIR'] = "$env:WINDIR/Fonts"
        $start.Environment['QT_FONT_DPI'] = '96'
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
            case = $case
            exitCode = $process.ExitCode
            passed = [bool]($report -and $report.passed -and $process.ExitCode -eq 0)
            reportExists = [bool]$report
            report = $reportPath
        }
        Write-Output ("Qt{0} {1}: passed={2}, exit {3}" -f $major, $case, $results[-1].passed, $process.ExitCode)
        $results | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/labels-safety-$Phase-matrix.json")
        @($results | Where-Object { $_.qt -eq $major }) | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $repo "build/labels-safety-$Phase-qt$major-matrix.json")
    }
}
if (@($results | Where-Object { -not $_.passed }).Count -gt 0) { exit 1 }
exit 0
