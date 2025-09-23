Param(
    [string]$ProjectPath = "$(Split-Path -Parent $PSCommandPath)\VirtualWarfare.uproject",
    [string]$UEPath = ""
)
function Fail($m){Write-Host "[ERROR] $m" -ForegroundColor Red; exit 1}
if(-not(Test-Path $ProjectPath)){Fail "Project not found: $ProjectPath"}
$ueDirs=@()
if($UEPath -and (Test-Path $UEPath)){$ueDirs+=$UEPath}
$eg="C:\Program Files\Epic Games"
if(Test-Path $eg){$ueDirs+=Get-ChildItem $eg -Dir|?{$_.Name -like "UE_5*"}|%{$_.FullName}}
if($ueDirs.Count -eq 0){Fail "UE5 not found. Install UE5."}
$UE=( $ueDirs|Sort-Object -Descending|Select-Object -First 1 )
$UVS=Join-Path $UE "Engine\Binaries\Win64\UnrealVersionSelector.exe"
if(-not(Test-Path $UVS)){Fail "UnrealVersionSelector missing at $UVS"}
# Align EngineAssociation
try{$json=Get-Content $ProjectPath -Raw|ConvertFrom-Json}catch{Fail "uproject JSON parse failed"}
$ver=(Split-Path $UE -Leaf)-replace "UE_",""
if($ver -match "^5\.\d+"){$json.EngineAssociation=$ver;($json|ConvertTo-Json -Depth 6)|Out-File $ProjectPath -Encoding utf8}
& $UVS /register | Out-Null
& $UVS $ProjectPath /projectfiles
if($LASTEXITCODE -ne 0){Fail "/projectfiles failed"}
# Build (best-effort)
$vswhere="C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
$msb=$null
if(Test-Path $vswhere){$msb=& $vswhere -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe
if($msb){$msb=$msb.Trim()}}
if(-not $msb){$msb=(Get-Command MSBuild -ErrorAction SilentlyContinue)?.Source}
if($msb){
  $sln=[IO.Path]::ChangeExtension($ProjectPath,".sln"); if(-not(Test-Path $sln)){ $cand=Get-ChildItem (Split-Path $ProjectPath) -Filter *.sln | Select -First 1; if($cand){$sln=$cand.FullName}}
  if(Test-Path $sln){ & "$msb" "$sln" /p:Configuration=DevelopmentEditor /p:Platform=Win64 }
}
Write-Host "Done. Open the .uproject in UE5." -ForegroundColor Green
