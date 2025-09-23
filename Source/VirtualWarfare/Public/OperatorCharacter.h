#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OperatorCharacter.generated.h"

class UPlayerSettings;
class UTutorialProgression;

UENUM() enum class EGadgetType : uint8 { Camera, Trap, BreachingCharge, Drone, Shield };
UENUM() enum class EWeaponType  : uint8 { AssaultRifle, SMG, DMR, Shotgun };

/** Player character with settings application and operator/gadget logic. */
UCLASS()
class VIRTUALWARFARE_API AOperatorCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AOperatorCharacter();

    UPROPERTY() UPlayerSettings* CurrentSettings = nullptr;
    UPROPERTY() UTutorialProgression* TutorialProgress = nullptr;

    UPROPERTY() TArray<FString> AllOperators;
    UPROPERTY() TSet<FString> UnlockedOperators;
    UPROPERTY() TArray<FString> AllGadgets;

    UPROPERTY() FString CurrentOperator;
    UPROPERTY() FString CurrentGadget;
    UPROPERTY() int32 PlayerCurrency = 0;

    void ApplyPlayerSettings(UPlayerSettings* Settings);
    void ApplyUnlockedFeatures();
    void EquipOperator(const FString& OperatorName);
    void EquipGadget(const FString& GadgetName);
    bool TryUnlockOperator(const FString& OperatorName);

    void UnlockGadget(EGadgetType Type);
    void UnlockWeapon(EWeaponType Type);
    void UnlockAttachment(int32 AttachmentEnum);
};
