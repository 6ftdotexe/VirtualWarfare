#include "WeaponBase.h"
#include "Characters/PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "DrawDebugHelpers.h"

AWeaponBase::AWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    AmmoInClip = ClipSize;
}

void AWeaponBase::BeginPlay(){ Super::BeginPlay(); }

void AWeaponBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(AWeaponBase, AmmoInClip);
}

void AWeaponBase::Initialize(APlayerCharacter* NewOwner)
{
    OwnerCharacter = NewOwner;
    SetOwner(NewOwner);
}

void AWeaponBase::ServerFire_Implementation(const FVector& CamLoc, const FVector& CamForward)
{
    if (!HasAuthority()) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (AmmoInClip <= 0 || Now < LastFireTime + FireInterval) return;

    LastFireTime = Now;
    AmmoInClip = FMath::Max(0, AmmoInClip - 1);

    const FVector Start = CamLoc;
    const FVector End   = Start + (CamForward * Range);

    PerformHitscan(Start, End);
    MulticastPlayFireEffects(Start, End);
}

void AWeaponBase::PerformHitscan(const FVector& Start, const FVector& End)
{
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(WeaponTrace), false);
    Params.AddIgnoredActor(this);
    if (OwnerCharacter) Params.AddIgnoredActor(OwnerCharacter);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

#if WITH_EDITOR
    DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Green : FColor::Red, false, 1.0f, 0, 1.0f);
#endif

    if (bHit && Hit.GetActor())
    {
        const FVector Dir = (End - Start).GetSafeNormal();
        UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Damage, Dir, Hit,
            OwnerCharacter ? OwnerCharacter->GetController() : nullptr, this, nullptr);
    }
}

void AWeaponBase::MulticastPlayFireEffects_Implementation(const FVector& Start, const FVector& End)
{
    // Add muzzle/impact FX here if desired.
}

void AWeaponBase::ServerReload_Implementation()
{
    AmmoInClip = ClipSize;
}
