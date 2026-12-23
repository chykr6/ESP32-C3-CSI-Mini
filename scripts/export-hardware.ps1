param([string]$Cli = 'kicad-cli')
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$name = 'ESP32-C3-CSI-Mini'
$sch = Join-Path $root "hardware/kicad/$name.kicad_sch"
$out = Join-Path $root 'dist/hardware'
New-Item -ItemType Directory -Force -Path $out | Out-Null

& $Cli sch erc --exit-code-violations -o "$out/erc.rpt" $sch
if ($LASTEXITCODE) { throw "ERC failed ($LASTEXITCODE). See $out/erc.rpt" }
& $Cli sch export pdf -o "$out/$name.pdf" $sch
if ($LASTEXITCODE) { throw "PDF export failed ($LASTEXITCODE)" }
& $Cli sch export netlist --format kicadxml -o "$out/$name.xml" $sch
if ($LASTEXITCODE) { throw "Netlist export failed ($LASTEXITCODE)" }
