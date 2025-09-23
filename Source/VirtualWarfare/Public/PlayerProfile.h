#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PlayerProfile.generated.h"

class UPlayerSettings;
class UTutorialProgression;

/** Per-user profile containing settings and tutorial progression. */
UCLASS(Blueprintable)
class VIRTUALWARFARE_API UPlayerProfile : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY() FString ProfileName;
    UPROPERTY() UPlayerSettings* Settings;
    UPROPERTY() UTutorialProgression* TutorialProgress;
    UPlayerProfile();
};
