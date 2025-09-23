#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponActor.generated.h"

/** Starter weapon with FireWeapon() and simple recoil. */
UCLASS()
class VIRTUALWARFARE_API AWeaponActor : public AActor
{
    GENERATED_BODY()
public:
    AWeaponActor();
protected:
    virtual void BeginPlay() override;
public:
    virtual void Tick(float DeltaTime) override;
    UFUNCTION(BlueprintCallable) void FireWeapon();
    UPROPERTY(EditAnywhere, Category="Weapon") float FireRate;
    UPROPERTY(EditAnywhere, Category="Weapon") float RecoilStrength;
    float LastFireTime;
};
