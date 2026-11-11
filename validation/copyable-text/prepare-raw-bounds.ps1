param(
    [string]$Snapshot = 'build/EControlStyle.cpp.before-italic-bearing'
)

$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$sourcePath = Join-Path $repo 'source/style/EControlStyle.cpp'
$snapshotPath = [IO.Path]::GetFullPath((Join-Path $repo $Snapshot))
$output = Join-Path $repo 'build/copyable-text-raw-bounds'
$original = [IO.File]::ReadAllText($snapshotPath)
$current = [IO.File]::ReadAllText($sourcePath)
$pattern = '(?ms)^void EControlStyle::drawGlyphRuns\(.*?^\}\r?\n'
$originalMethod = [regex]::Match($original, $pattern)
$currentMethod = [regex]::Match($current, $pattern)
if (-not $originalMethod.Success -or -not $currentMethod.Success) {
    throw 'drawGlyphRuns must be present in both source files'
}
$diagnostic = $current.Substring(0, $currentMethod.Index) + $originalMethod.Value + $current.Substring($currentMethod.Index + $currentMethod.Length)
$diagnostic = $diagnostic.Replace('#include "../', '#include "../../source/')
New-Item -ItemType Directory -Force -Path $output | Out-Null
$diagnosticPath = Join-Path $output 'EControlStyle.cpp'
[IO.File]::WriteAllText($diagnosticPath, $diagnostic)
$hasher = [Security.Cryptography.SHA256]::Create()
try {
    $methodHash = [Convert]::ToHexString($hasher.ComputeHash([Text.Encoding]::UTF8.GetBytes($originalMethod.Value))).ToLowerInvariant()
}
finally {
    $hasher.Dispose()
}
[ordered]@{
    originalSnapshot = $snapshotPath
    originalSnapshotSha256 = (Get-FileHash -LiteralPath $snapshotPath -Algorithm SHA256).Hash.ToLowerInvariant()
    originalDrawGlyphRunsSha256 = $methodHash
    currentSource = $sourcePath
    currentSourceSha256 = (Get-FileHash -LiteralPath $sourcePath -Algorithm SHA256).Hash.ToLowerInvariant()
    diagnosticSource = $diagnosticPath
    diagnosticSourceSha256 = (Get-FileHash -LiteralPath $diagnosticPath -Algorithm SHA256).Hash.ToLowerInvariant()
    changes = @('Replace only drawGlyphRuns with the exact original method body', 'Adapt relative project includes for the build directory')
} | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $output 'metadata.json')
