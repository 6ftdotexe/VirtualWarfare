#pragma once
#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAchievementUnlocked, const FString&, AchievementName);

UCLASS()
class VIRTUALWARFARE_API UMyGameInstance : public UGameInstance
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadOnly, Category="Progress")
    int32 TotalKills = 0;

    UPROPERTY(BlueprintAssignable, Category="Progress")
    FAchievementUnlocked OnAchievementUnlocked;

    UFUNCTION(BlueprintCallable, Category="Progress") void AddKill();
    UFUNCTION(BlueprintCallable, Category="Progress") void UnlockAchievement(const FString& Name);
};
