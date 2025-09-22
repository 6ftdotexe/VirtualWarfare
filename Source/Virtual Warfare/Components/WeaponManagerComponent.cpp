#include "WeaponManagerComponent.h"
#include "Weapons/WeaponBase.h"
#include "Net/UnrealNetwork.h"

UWeaponManagerComponent::UWeaponManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UWeaponManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(UWeaponManagerComponent, EquippedWeapon);
}

void UWeaponManagerComponent::EquipWeapon(TSubclassOf<AWeaponBase> WeaponClass)
{
    if (!GetOwner() || !WeaponClass) return;

    FActorSpawnParameters Params;
    Params.Owner = GetOwner();
    Params.Instigator = Cast<APawn>(GetOwner());

    if (AWeaponBase* NewWep = GetWorld()->SpawnActor<AWeaponBase>(WeaponClass, Params))
    {
        NewWep->AttachToComponent(Cast<AActor>(GetOwner())->GetRootComponent(),
                                  FAttachmentTransformRules::SnapToTargetNotIncludingScale);
        NewWep->Initialize(nullptr);
        EquippedWeapon = NewWep;
    }
}

void UWeaponManagerComponent::Fire(const FVector& CamLoc, const FVector& CamForward)
{
    if (EquippedWeapon) EquippedWeapon->ServerFire(CamLoc, CamForward);
}

void UWeaponManagerComponent::Reload()
{
    if (EquippedWeapon) EquippedWeapon->ServerReload();
}
