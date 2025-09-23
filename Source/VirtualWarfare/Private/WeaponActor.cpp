#include "WeaponActor.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AWeaponActor::AWeaponActor()
{
    PrimaryActorTick.bCanEverTick = true;
    FireRate = 0.25f;
    RecoilStrength = 2.0f;
    LastFireTime = -FireRate;
}
void AWeaponActor::BeginPlay(){ Super::BeginPlay(); }
void AWeaponActor::Tick(float DeltaTime){ Super::Tick(DeltaTime); }
void AWeaponActor::FireWeapon()
{
    const float T = GetWorld()->GetTimeSeconds();
    if (T - LastFireTime >= FireRate)
    {
        LastFireTime = T;
        if (APlayerController* PC = UGameplayStatics::GetPlayerController(this,0))
            PC->ClientMessage(TEXT("Weapon fired!"));
        FRotator R = GetActorRotation(); R.Pitch -= RecoilStrength; SetActorRotation(R);
    }
}
