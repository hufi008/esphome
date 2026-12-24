$ErrorActionPreference = 'Stop'

$deviceDirectory = Join-Path (Split-Path -Parent $PSScriptRoot) 'devices'
$esphome = Get-Command esphome -CommandType Application -ErrorAction SilentlyContinue

if (-not $esphome) {
    Write-Error 'ESPHome CLI "esphome" was not found in PATH.'
    exit 127
}

$devices = @(
    Get-ChildItem -LiteralPath $deviceDirectory -File -Filter '*.yaml' |
        Where-Object { $_.Name -notlike '*_IB*' } |
        Sort-Object Name
)

if ($devices.Count -eq 0) {
    Write-Error "No device YAML files found in $deviceDirectory"
    exit 1
}

$failed = [System.Collections.Generic.List[string]]::new()

foreach ($device in $devices) {
    Write-Host ''
    Write-Host "=== COMPILE: $($device.Name) ===" -ForegroundColor Cyan

    & $esphome.Source compile $device.FullName
    $exitCode = $LASTEXITCODE

    if ($exitCode -eq 0) {
        Write-Host "OK: $($device.Name)" -ForegroundColor Green
    }
    else {
        Write-Host "FAILED ($exitCode): $($device.Name)" -ForegroundColor Red
        $failed.Add($device.Name)
    }
}

Write-Host ''
Write-Host '=== COMPILE SUMMARY ===' -ForegroundColor Cyan
Write-Host "Succeeded: $($devices.Count - $failed.Count)"
Write-Host "Failed:    $($failed.Count)"

if ($failed.Count -gt 0) {
    $failed | ForEach-Object { Write-Host " - $_" -ForegroundColor Red }
    exit 1
}

Write-Host 'All device configurations compiled successfully.' -ForegroundColor Green
exit 0
