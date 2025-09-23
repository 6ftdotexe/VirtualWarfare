#include "OperatorController.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Widgets/SWeakWidget.h"
#include "SUnifiedOverlayWidget.h"
#include "ProfileManager.h"
#include "CloudProfileManager.h"
#include "PlayerProfile.h"
#include "OperatorCharacter.h"

AOperatorController::AOperatorController()
{
    bShowMouseCursor = false;
    ProfileManager = NewObject<UProfileManager>(this);
    CloudProfileManager = NewObject<UCloudProfileManager>(this);
    if (CloudProfileManager) CloudProfileManager->LocalProfileManager = ProfileManager;
}

void AOperatorController::BeginPlay()
{
    Super::BeginPlay();
    if (ProfileManager) ProfileManager->LoadProfiles();
    if (CloudProfileManager) CloudProfileManager->SyncProfiles();
    if (ProfileManager && ProfileManager->ActiveProfile) ApplyProfileSettings(ProfileManager->ActiveProfile);
}

void AOperatorController::SetupInputComponent()
{
    Super::SetupInputComponent();
    BindHotkeys();
}

void AOperatorController::BindHotkeys()
{
    InputComponent->BindAction("ToggleOverlay", IE_Pressed, this, &AOperatorController::ToggleUnifiedOverlay);
    InputComponent->BindAction("QuickSwitchNext", IE_Pressed, this, &AOperatorController::QuickSwitchNextProfile);
    InputComponent->BindAction("QuickSwitchPrev", IE_Pressed, this, &AOperatorController::QuickSwitchPreviousProfile);
}

void AOperatorController::ToggleUnifiedOverlay()
{
    if (!UnifiedOverlayWidget.IsValid())
    {
        SAssignNew(UnifiedOverlayWidget, SUnifiedOverlayWidget)
            .OperatorCharacter(GetPawn<AOperatorCharacter>());
        if (GEngine && GEngine->GameViewport)
        {
            GEngine->GameViewport->AddViewportWidgetContent(
                SNew(SWeakWidget).PossiblyNullContent(UnifiedOverlayWidget.ToSharedRef())
            );
            bShowMouseCursor = true;
            SetInputMode(FInputModeGameAndUI());
        }
    }
    else
    {
        if (GEngine && GEngine->GameViewport)
            GEngine->GameViewport->RemoveViewportWidgetContent(UnifiedOverlayWidget.ToSharedRef());
        UnifiedOverlayWidget.Reset();
        bShowMouseCursor = false;
        SetInputMode(FInputModeGameOnly());
    }
}

void AOperatorController::QuickSwitchNextProfile()
{
    if (!ProfileManager || ProfileManager->Profiles.Num() <= 1) return;
    const int32 Cur = ProfileManager->Profiles.IndexOfByKey(ProfileManager->ActiveProfile);
    const int32 Next = (Cur + 1) % ProfileManager->Profiles.Num();
    UPlayerProfile* NewProfile = ProfileManager->Profiles[Next];
    ProfileManager->SetActiveProfile(NewProfile);
    ApplyProfileSettings(NewProfile);
}

void AOperatorController::QuickSwitchPreviousProfile()
{
    if (!ProfileManager || ProfileManager->Profiles.Num() <= 1) return;
    const int32 Cur = ProfileManager->Profiles.IndexOfByKey(ProfileManager->ActiveProfile);
    const int32 Prev = (Cur - 1 + ProfileManager->Profiles.Num()) % ProfileManager->Profiles.Num();
    UPlayerProfile* NewProfile = ProfileManager->Profiles[Prev];
    ProfileManager->SetActiveProfile(NewProfile);
    ApplyProfileSettings(NewProfile);
}

void AOperatorController::ApplyProfileSettings(UPlayerProfile* Profile)
{
    if (!Profile) return;
    if (AOperatorCharacter* Op = GetPawn<AOperatorCharacter>())
    {
        Op->ApplyPlayerSettings(Profile->Settings);
        Op->TutorialProgress = Profile->TutorialProgress;
        Op->ApplyUnlockedFeatures();
        if (UnifiedOverlayWidget.IsValid()) UnifiedOverlayWidget->RebuildForOperator(Op);
        if (ProfileManager) ProfileManager->SaveProfiles();
        if (CloudProfileManager) CloudProfileManager->UploadProfile(Profile);
    }
}

void AOperatorController::VerifyActiveProfileWithCloud()
{
    if (!ProfileManager || !ProfileManager->ActiveProfile) return;
    if (CloudProfileManager) CloudProfileManager->DownloadProfile(ProfileManager->ActiveProfile->ProfileName);
    ApplyProfileSettings(ProfileManager->ActiveProfile);
}
