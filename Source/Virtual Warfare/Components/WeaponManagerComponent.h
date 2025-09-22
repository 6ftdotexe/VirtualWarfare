#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponManagerComponent.generated.h"

class AWeaponBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VIRTUALWARFARE_API UWeaponManagerComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UWeaponManagerComponent();

    UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    AWeaponBase* EquippedWeapon;

    void EquipWeapon(TSubclassOf<AWeaponBase> WeaponClass);
    void Fire(const FVector& CamLoc, const FVector& CamForward);
    void Reload();

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
};
