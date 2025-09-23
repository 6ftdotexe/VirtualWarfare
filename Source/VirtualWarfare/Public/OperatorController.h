#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "OperatorController.generated.h"

class UProfileManager;
class UCloudProfileManager;
class UPlayerProfile;
class SUnifiedOverlayWidget;
class AOperatorCharacter;

/** Manages active profile, overlay, and cloud sync stubs. */
UCLASS()
class VIRTUALWARFARE_API AOperatorController : public APlayerController
{
    GENERATED_BODY()
public:
    AOperatorController();
    UPROPERTY() UProfileManager* ProfileManager;
    UPROPERTY() UCloudProfileManager* CloudProfileManager;

    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

    void ToggleUnifiedOverlay();
    void QuickSwitchNextProfile();
    void QuickSwitchPreviousProfile();
    void ApplyProfileSettings(UPlayerProfile* Profile);
    void VerifyActiveProfileWithCloud();

private:
    void BindHotkeys();
    TSharedPtr<SUnifiedOverlayWidget> UnifiedOverlayWidget;
};
