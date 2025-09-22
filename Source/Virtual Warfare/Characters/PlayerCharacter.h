#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

class AWeaponBase;

UCLASS()
class VIRTUALWARFARE_API APlayerCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    APlayerCharacter();
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category="Stats")
    float Health;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
    float MaxHealth;

    UFUNCTION(BlueprintCallable, Category="Stats")
    float GetHealthPercent() const { return MaxHealth > 0.f ? Health / MaxHealth : 0.f; }

    UPROPERTY(EditDefaultsOnly, Category="Weapon")
    TSubclassOf<AWeaponBase> DefaultWeaponClass;

    UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    AWeaponBase* CurrentWeapon;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    int32 GetAmmoInClip() const;

protected:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Rate);
    void LookUp(float Rate);
    void InputFirePressed();
    void InputReload();
    void SpawnAndAttachDefaultWeapon();

    UFUNCTION(Server, Reliable, WithValidation)
    void Server_RequestFire(const FVector& CameraLocation, const FVector& CameraForward);
    void Server_RequestFire_Implementation(const FVector& CameraLocation, const FVector& CameraForward);
    bool Server_RequestFire_Validate(const FVector&, const FVector&) { return true; }

    UFUNCTION(Server, Reliable, WithValidation)
    void Server_RequestReload();
    void Server_RequestReload_Implementation();
    bool Server_RequestReload_Validate() { return true; }

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
