#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

class APlayerCharacter;

UCLASS()
class VIRTUALWARFARE_API AWeaponBase : public AActor
{
    GENERATED_BODY()
public:
    AWeaponBase();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void Initialize(APlayerCharacter* NewOwner);

    UFUNCTION(Server, Reliable, WithValidation)
    void ServerFire(const FVector& CameraLocation, const FVector& CameraForward);
    void ServerFire_Implementation(const FVector& CameraLocation, const FVector& CameraForward);
    bool ServerFire_Validate(const FVector&, const FVector&) { return true; }

    UFUNCTION(NetMulticast, Unreliable)
    void MulticastPlayFireEffects(const FVector& Start, const FVector& End);
    void MulticastPlayFireEffects_Implementation(const FVector& Start, const FVector& End);

    UFUNCTION(Server, Reliable, WithValidation)
    void ServerReload();
    void ServerReload_Implementation();
    bool ServerReload_Validate() { return true; }

    UPROPERTY(EditDefaultsOnly, Category="Weapon") float Damage = 25.f;
    UPROPERTY(EditDefaultsOnly, Category="Weapon") float FireInterval = 0.12f;
    UPROPERTY(EditDefaultsOnly, Category="Weapon") int32 ClipSize = 30;
    UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category="Weapon") int32 AmmoInClip = 30;
    UPROPERTY(EditDefaultsOnly, Category="Weapon") float Range = 10000.f;

protected:
    virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;

    void PerformHitscan(const FVector& Start, const FVector& End);

    UPROPERTY() APlayerCharacter* OwnerCharacter = nullptr;
    float LastFireTime = -9999.f;
};
