Param([string]$ProjectPath = "$(Split-Path -Parent $PSCommandPath)\VirtualWarfare.uproject")
Write-Host "UE5 Diagnose"
$eg="C:\Program Files\Epic Games"
if(Test-Path $eg){ Get-ChildItem $eg -Dir | ? Name -like "UE_5*" | Select Name,FullName | ft -AutoSize } else { Write-Host "Epic Games folder not found."}
$uvs=Get-ChildItem "C:\Program Files\Epic Games\UE_5*\Engine\Binaries\Win64\UnrealVersionSelector.exe" -ErrorAction SilentlyContinue
$uvs | Select FullName | ft -AutoSize
if(Test-Path $ProjectPath){ try{$j=Get-Content $ProjectPath -Raw|ConvertFrom-Json; $j|Select FileVersion,EngineAssociation,Modules|fl}catch{Write-Host "uproject parse failed"} } else {Write-Host "uproject not found"}
$vswhere="C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
if(Test-Path $vswhere){ & "$vswhere" -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe }
Write-Host "Try /projectfiles:"
if($uvs){ & $($uvs[0].FullName) $ProjectPath /projectfiles; Write-Host "Exit: $LASTEXITCODE" }
