#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

UCLASS()
class VIRTUALWARFARE_API AMyGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AMyGameMode();

    /** Server-only: update PlayerStates after a kill */
    UFUNCTION(BlueprintCallable, Category="Game")
    void ReportKill(class APlayerState* Killer, class APlayerState* Victim);
};
