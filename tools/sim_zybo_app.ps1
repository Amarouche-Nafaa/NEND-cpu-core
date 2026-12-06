param(
    [ValidateSet('life', 'weighted_min', 'pid_controller')]
    [string]$App = 'life',
    [string]$IcarusBin = 'C:\iverilog\bin'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$out = Join-Path $root 'build/zybo'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$iverilog = Join-Path $IcarusBin 'iverilog.exe'
$vvp = Join-Path $IcarusBin 'vvp.exe'
if (-not (Test-Path $iverilog)) {
    $cmd = Get-Command iverilog -ErrorAction SilentlyContinue
    if ($cmd) { $iverilog = $cmd.Source } else {
        throw "Cannot find iverilog.exe. Set -IcarusBin to its bin folder (for example C:\iverilog\bin)."
    }
}
if (-not (Test-Path $vvp)) {
    $cmd = Get-Command vvp -ErrorAction SilentlyContinue
    if ($cmd) { $vvp = $cmd.Source } else {
        throw "Cannot find vvp.exe. Add the Icarus Verilog bin folder to PATH or set -IcarusBin."
    }
}

$mode = switch ($App) {
    'life' { 0 }
    'weighted_min' { 1 }
    'pid_controller' { 2 }
}
$firmware = Join-Path $out "$App.hex"
if (-not (Test-Path $firmware)) {
    throw "Missing $firmware. Build it first with .\tools\build_zybo_apps.ps1 -App $App"
}
Copy-Item -Force $firmware (Join-Path $out 'sim.hex')

$core = @(
    'src/cpu_sv_package.sv',
    'src/alu.sv', 'src/alu_in_muxes.sv', 'src/bcu.sv', 'src/ctrl.sv',
    'src/decoder.sv', 'src/csr_file.sv', 'src/trap_ctrl.sv', 'src/lau.sv',
    'src/next_pc_logic.sv', 'src/pc_plus_4.sv', 'src/pc_reg.sv',
    'src/reg_file.sv', 'src/rf_wb_mux.sv', 'src/sau.sv',
    'src/NEND_top/NEND_cpu_core.sv',
    'src/fpga/vga_timing.sv', 'src/fpga/nend_zybo_soc.sv',
    'tests/nend_zybo_soc_tb.sv'
)
$simExe = Join-Path $out 'nend_zybo_soc_tb.vvp'
$iverilogArgs = @('-g2012', '-Wall', '-s', 'nend_zybo_soc_tb',
                 "-Pnend_zybo_soc_tb.EXPECT_MODE=$mode", '-o', $simExe) +
                @($core | ForEach-Object { Join-Path $root $_ })

Push-Location $root
try {
    & $iverilog @iverilogArgs
    if ($LASTEXITCODE -ne 0) { throw 'Icarus Verilog compile failed.' }
    & $vvp $simExe
    if ($LASTEXITCODE -ne 0) { throw 'SoC simulation failed.' }
}
finally {
    Pop-Location
}
