#include "MyGameInstance.h"

void UMyGameInstance::AddKill()
{
    ++TotalKills;
    if (TotalKills % 100 == 0)
    {
        UnlockAchievement(FString::Printf(TEXT("%d Kills"), TotalKills));
    }
}

void UMyGameInstance::UnlockAchievement(const FString& Name)
{
    OnAchievementUnlocked.Broadcast(Name);
    // Persist to SaveGame here if desired.
}
