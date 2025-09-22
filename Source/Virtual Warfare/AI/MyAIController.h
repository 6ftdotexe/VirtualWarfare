#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "MyAIController.generated.h"

UCLASS()
class VIRTUALWARFARE_API AMyAIController : public AAIController
{
    GENERATED_BODY()
public:
    AMyAIController();

    UPROPERTY(EditInstanceOnly, Category="AI")
    TArray<AActor*> PatrolPoints;

protected:
    virtual void OnPossess(APawn* InPawn) override;
    UFUNCTION() void GoToNextPatrolPoint();
    int32 CurrentIndex = 0;
};
