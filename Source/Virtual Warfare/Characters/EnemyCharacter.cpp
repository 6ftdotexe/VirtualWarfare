#include "EnemyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Controller.h"
#include "GameFramework/MyGameMode.h"
#include "GameFramework/PlayerState.h"

AEnemyCharacter::AEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    Health = MaxHealth;
}

void AEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
}

float AEnemyCharacter::TakeDamage(float Dmg, const FDamageEvent& DE, AController* Instigator, AActor* Causer)
{
    const float Actual = Super::TakeDamage(Dmg, DE, Instigator, Causer);
    if (!HasAuthority() || Actual <= 0.f) return Actual;
    Health = FMath::Clamp(Health - Actual, 0.f, MaxHealth);
    if (Health <= 0.f) Die(Instigator);
    return Actual;
}

void AEnemyCharacter::Die(AController* KillerController)
{
    if (!HasAuthority()) return;
    if (AMyGameMode* GM = Cast<AMyGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GM->ReportKill(KillerController ? KillerController->PlayerState : nullptr, nullptr);
    }
    Destroy();
}
