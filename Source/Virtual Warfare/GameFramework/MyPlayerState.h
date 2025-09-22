#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"

UCLASS()
class VIRTUALWARFARE_API AMyPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    AMyPlayerState();

    UPROPERTY(ReplicatedUsing=OnRep_Kills, BlueprintReadOnly, Category="Stats")
    int32 Kills = 0;

    UPROPERTY(ReplicatedUsing=OnRep_Deaths, BlueprintReadOnly, Category="Stats")
    int32 Deaths = 0;

    void AddKill();
    void AddDeath();

protected:
    UFUNCTION() void OnRep_Kills();
    UFUNCTION() void OnRep_Deaths();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
};
