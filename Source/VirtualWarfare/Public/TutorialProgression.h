#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "TutorialProgression.generated.h"

/** Tracks tutorial steps and operator unlock tokens Operator_<Name>. */
UCLASS(Blueprintable)
class VIRTUALWARFARE_API UTutorialProgression : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY() int32 CurrentStep = 0;
    UPROPERTY() TSet<FString> UnlockedFeatures;
    UFUNCTION() void CompleteStep(const FString& FeatureToUnlock)
    {
        CurrentStep++;
        if (!FeatureToUnlock.IsEmpty() && FeatureToUnlock.StartsWith(TEXT("Operator_")))
        {
            UnlockedFeatures.Add(FeatureToUnlock);
        }
    }
};
