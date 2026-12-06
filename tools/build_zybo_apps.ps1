param(
    [ValidateSet('life', 'weighted_min', 'pid_controller')]
    [string]$App = 'life',
    [string]$Cross = 'riscv64-unknown-elf-'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$out = Join-Path $root 'build/zybo'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$gcc = "${Cross}gcc"
$objcopy = "${Cross}objcopy"
$objdump = "${Cross}objdump"
foreach ($tool in @($gcc, $objcopy, $objdump)) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        throw "Cannot find $tool. Install a bare-metal RV32 RISC-V GCC toolchain and add its bin directory to PATH."
    }
}

$arch = @('-march=rv32i_zicsr', '-mabi=ilp32')
$cflags = @('-Os', '-Wall', '-Wextra', '-ffreestanding', '-fno-builtin',
            '-nostdlib', '-ffunction-sections', '-fdata-sections', '-fno-common',
            "-I$(Join-Path $root 'sw/zybo')")
$crt0 = Join-Path $out 'crt0.o'
$runtime = Join-Path $out 'rv32i_runtime.o'
$obj = Join-Path $out "$App.o"
$elf = Join-Path $out "$App.elf"
$bin = Join-Path $out "$App.bin"
$hex = Join-Path $out "$App.hex"
$dump = Join-Path $out "$App.dump"
$map = Join-Path $out "$App.map"
$linkerScript = Join-Path $root 'sw/zybo/link_8k.ld'

& $gcc @arch '-c' (Join-Path $root 'sw/zybo/crt0.S') '-o' $crt0
if ($LASTEXITCODE -ne 0) { throw 'RISC-V startup assembly compilation failed.' }
& $gcc @arch '-c' (Join-Path $root 'sw/zybo/rv32i_runtime.S') '-o' $runtime
if ($LASTEXITCODE -ne 0) { throw 'RV32I runtime assembly compilation failed.' }
& $gcc @arch @cflags '-c' (Join-Path $root "sw/apps/$App.c") '-o' $obj
if ($LASTEXITCODE -ne 0) { throw "Compilation failed for $App.c." }
& $gcc @arch '-nostdlib' "-T$linkerScript" '-Wl,--gc-sections' "-Wl,-Map,$map" `
    $crt0 $runtime $obj '-o' $elf
if ($LASTEXITCODE -ne 0) { throw "Link failed for $App." }
& $objcopy '-O' 'binary' $elf $bin
if ($LASTEXITCODE -ne 0) { throw "objcopy failed for $App." }
$disassembly = & $objdump '-d' '-M' 'numeric,no-aliases' $elf
if ($LASTEXITCODE -ne 0) { throw "objdump failed for $App." }
[System.IO.File]::WriteAllLines($dump, $disassembly, [System.Text.Encoding]::ASCII)

$python = Get-Command python -ErrorAction SilentlyContinue
if (-not $python) { throw 'Python 3 is required to convert the binary image to HEX.' }
& $python.Source (Join-Path $root 'tools/bin_to_hex.py') $bin $hex
if ($LASTEXITCODE -ne 0) { throw "HEX generation failed for $App." }

Write-Host "Built $elf"
Write-Host "Firmware image: $hex"
