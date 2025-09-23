#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ProfileManager.generated.h"

class UPlayerProfile;

/** Holds profiles, active profile, and simple persistence. */
UCLASS(Blueprintable)
class VIRTUALWARFARE_API UProfileManager : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY() TArray<UPlayerProfile*> Profiles;
    UPROPERTY() UPlayerProfile* ActiveProfile = nullptr;

    UFUNCTION() void CreateProfile(const FString& Name);
    UFUNCTION() void SetActiveProfile(UPlayerProfile* Profile);
    UFUNCTION() void SaveProfiles();
    UFUNCTION() void LoadProfiles();
};
