#include "OperatorCharacter.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerCameraManager.h"
#include "PlayerSettings.h"
#include "TutorialProgression.h"

AOperatorCharacter::AOperatorCharacter()
{
    PlayerCurrency = 1000;
    AllGadgets = { TEXT("Camera"), TEXT("Trap"), TEXT("BreachingCharge"), TEXT("Drone"), TEXT("Shield") };
    AllOperators = { TEXT("Sentinel"), TEXT("Breaker"), TEXT("Warden"), TEXT("Phantom") };
    UnlockedOperators = { TEXT("Sentinel") };
}

void AOperatorCharacter::ApplyPlayerSettings(UPlayerSettings* Settings)
{
    CurrentSettings = Settings;
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (PC->PlayerCameraManager)
        {
            const int32 NewFOV = (Settings ? Settings->FOV : 90);
            PC->PlayerCameraManager->SetFOV(NewFOV);
        }
    }
}

void AOperatorCharacter::ApplyUnlockedFeatures()
{
    UnlockGadget(EGadgetType::Camera);
    UnlockGadget(EGadgetType::Trap);
    UnlockGadget(EGadgetType::BreachingCharge);
    UnlockGadget(EGadgetType::Drone);
    UnlockGadget(EGadgetType::Shield);
    UnlockWeapon(EWeaponType::AssaultRifle);
    UnlockAttachment(0);

    if (TutorialProgress)
    {
        for (const FString& Token : TutorialProgress->UnlockedFeatures)
        {
            if (Token.StartsWith(TEXT("Operator_")))
            {
                const FString OpName = Token.RightChop(9);
                UnlockedOperators.Add(OpName);
            }
        }
    }

    if (!UnlockedOperators.Contains(CurrentOperator) && UnlockedOperators.Num() > 0)
    {
        CurrentOperator = UnlockedOperators.Array()[0];
    }
    if (AllGadgets.Find(CurrentGadget) == INDEX_NONE && AllGadgets.Num() > 0)
    {
        CurrentGadget = AllGadgets[0];
    }
}

void AOperatorCharacter::EquipOperator(const FString& OperatorName)
{
    if (!UnlockedOperators.Contains(OperatorName)) return;
    CurrentOperator = OperatorName;
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->ClientMessage(FString::Printf(TEXT("Equipped operator: %s"), *OperatorName));
    }
}

void AOperatorCharacter::EquipGadget(const FString& GadgetName)
{
    if (AllGadgets.Find(GadgetName) == INDEX_NONE) return;
    CurrentGadget = GadgetName;
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->ClientMessage(FString::Printf(TEXT("Equipped gadget: %s"), *GadgetName));
    }
}

bool AOperatorCharacter::TryUnlockOperator(const FString& OperatorName)
{
    if (UnlockedOperators.Contains(OperatorName)) return true;
    const int32 Cost = 500;
    if (PlayerCurrency >= Cost)
    {
        PlayerCurrency -= Cost;
        UnlockedOperators.Add(OperatorName);
        return true;
    }
    return false;
}

void AOperatorCharacter::UnlockGadget(EGadgetType) {}
void AOperatorCharacter::UnlockWeapon(EWeaponType) {}
void AOperatorCharacter::UnlockAttachment(int32) {}
