// In MyHUD.cpp
#include "MyHUD.h"
#include "Engine/Canvas.h"
#include "MyHUD.h"
#include "Engine/Canvas.h"
#include "Characters/PlayerCharacter.h"
#include "GameFramework/MyPlayerState.h"

void AMyHUD::DrawHUD()
{
    Super::DrawHUD();

    APlayerController* PCtrl = GetOwningPlayerController();
    APawn* Pawn = GetOwningPawn();
    if (!PCtrl || !Pawn) return;

    const APlayerCharacter* PC = Cast<APlayerCharacter>(Pawn);
    const AMyPlayerState* PS = PCtrl->GetPlayerState<AMyPlayerState>();

    // Health bar
    if (PC)
    {
        const float pct = FMath::Clamp(PC->GetHealthPercent(), 0.f, 1.f);
        DrawRect(FLinearColor::Black, 50, 50, 202, 22);
        DrawRect(FLinearColor::Red,   51, 51, 200.f * pct, 20);
    }

    // Ammo
    if (PC)
    {
        const int32 Ammo = PC->GetAmmoInClip();
        DrawText(FString::Printf(TEXT("Ammo: %d"), Ammo), FColor::White, 50, 80, nullptr, 1.0f, false);
    }

    // Kills
    if (PS)
    {
        DrawText(FString::Printf(TEXT("Kills: %d"), PS->Kills), FColor::Yellow, 50, 110, nullptr, 1.0f, false);
    }

    // Crosshair
    const float cx = Canvas->SizeX * 0.5f;
    const float cy = Canvas->SizeY * 0.5f;
    DrawLine(cx - 6, cy, cx + 6, cy, FLinearColor::White);
    DrawLine(cx, cy - 6, cx, cy + 6, FLinearColor::White);
}
