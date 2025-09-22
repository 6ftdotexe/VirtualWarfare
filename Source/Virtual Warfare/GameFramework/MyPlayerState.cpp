#include "MyPlayerState.h"
#include "Net/UnrealNetwork.h"

AMyPlayerState::AMyPlayerState()
{
    Kills = 0; Deaths = 0;
}

void AMyPlayerState::AddKill()  { ++Kills;  OnRep_Kills();  }
void AMyPlayerState::AddDeath() { ++Deaths; OnRep_Deaths(); }

void AMyPlayerState::OnRep_Kills()  { /* update HUD if desired */ }
void AMyPlayerState::OnRep_Deaths() { /* update HUD if desired */ }

void AMyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(AMyPlayerState, Kills);
    DOREPLIFETIME(AMyPlayerState, Deaths);
}
