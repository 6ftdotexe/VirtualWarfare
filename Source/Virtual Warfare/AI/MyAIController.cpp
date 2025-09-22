#include "MyAIController.h"
#include "TimerManager.h"

AMyAIController::AMyAIController()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AMyAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    CurrentIndex = 0;
    GoToNextPatrolPoint();
}

void AMyAIController::GoToNextPatrolPoint()
{
    if (PatrolPoints.Num() == 0 || !GetPawn()) return;

    MoveToActor(PatrolPoints[CurrentIndex], 5.0f, true, true, true, 0, true);

    FTimerHandle Handle;
    GetWorldTimerManager().SetTimer(Handle, this, &AMyAIController::GoToNextPatrolPoint, 4.0f, false);
    CurrentIndex = (CurrentIndex + 1) % PatrolPoints.Num();
}
