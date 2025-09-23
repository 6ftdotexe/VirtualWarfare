#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "CloudProfileManager.generated.h"

class UProfileManager;
class UPlayerProfile;

/** Stubbed cloud manager to upload/download/sync profiles. */
UCLASS(Blueprintable)
class VIRTUALWARFARE_API UCloudProfileManager : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY() UProfileManager* LocalProfileManager = nullptr;
    UFUNCTION() void UploadProfile(UPlayerProfile* Profile);
    UFUNCTION() void DownloadProfile(const FString& ProfileName);
    UFUNCTION() void SyncProfiles();
};
