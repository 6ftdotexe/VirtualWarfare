#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PlayerSettings.generated.h"

/** Stores per-profile options: accessibility, HUD, input, view, audio. */
UCLASS(Blueprintable)
class VIRTUALWARFARE_API UPlayerSettings : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Category="Accessibility") bool bEnableDeafHUDIndicators = false;
    UPROPERTY(EditAnywhere, Category="HUD") bool bShowGadgetsHUD = true;
    UPROPERTY(EditAnywhere, Category="Input") float MouseSensitivity = 1.0f;
    UPROPERTY(EditAnywhere, Category="Input") bool bInvertYAxis = false;
    UPROPERTY(EditAnywhere, Category="View") int32 FOV = 90;
    UPROPERTY(EditAnywhere, Category="Audio") float MasterVolume = 1.0f;
    UPROPERTY(EditAnywhere, Category="Audio") float MusicVolume = 0.6f;
    UPROPERTY(EditAnywhere, Category="Audio") float EffectsVolume = 0.9f;
    UPROPERTY(EditAnywhere, Category="Audio") float VoiceChatVolume = 0.8f;
};
