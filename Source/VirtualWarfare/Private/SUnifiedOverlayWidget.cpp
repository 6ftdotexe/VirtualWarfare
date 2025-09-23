#include "SUnifiedOverlayWidget.h"
#include "OperatorCharacter.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SComboBox.h"
#include "Widgets/Images/SImage.h"

void SUnifiedOverlayWidget::Construct(const FArguments& InArgs)
{
    PlayerCharacter = InArgs._OperatorCharacter;
    ChildSlot
    [
        SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight().Padding(8)
        [
            SNew(STextBlock).Text(FText::FromString(TEXT("Unified Overlay (Slate)")))
        ]
        + SVerticalBox::Slot().AutoHeight().Padding(8)
        [
            SAssignNew(OperatorListBox, SVerticalBox)
        ]
        + SVerticalBox::Slot().AutoHeight().Padding(8)
        [
            SNew(STextBlock).Text(FText::FromString(TEXT("Gadget:")))
        ]
        + SVerticalBox::Slot().AutoHeight().Padding(8)
        [
            SAssignNew(GadgetCombo, SComboBox<TSharedPtr<FString>>)
            .OptionsSource(&GadgetOptions)
            .OnGenerateWidget(this, &SUnifiedOverlayWidget::MakeGadgetItemWidget)
            .OnSelectionChanged(this, &SUnifiedOverlayWidget::OnGadgetSelected)
            [
                SNew(STextBlock).Text(FText::FromString(TEXT("Select Gadget")))
            ]
        ]
        + SVerticalBox::Slot().AutoHeight().Padding(8)
        [
            SAssignNew(ProfileStatusText, STextBlock)
            .Text(FText::FromString(TEXT("Profile: OK")))
        ]
    ];
    RefreshOperatorList();
    RefreshGadgets();
}

void SUnifiedOverlayWidget::RebuildForOperator(AOperatorCharacter* NewOp)
{
    PlayerCharacter = NewOp;
    RefreshOperatorList();
    RefreshGadgets();
}

void SUnifiedOverlayWidget::RefreshOperatorList()
{
    if (!OperatorListBox.IsValid() || !PlayerCharacter.IsValid()) return;
    OperatorListBox->ClearChildren();
    for (const FString& Op : PlayerCharacter->AllOperators)
    {
        const bool bUnlocked = PlayerCharacter->UnlockedOperators.Contains(Op);
        OperatorListBox->AddSlot().AutoHeight()[
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot().AutoWidth().Padding(4)[
                SNew(STextBlock)
                .Text(FText::FromString(Op))
            ]
            + SHorizontalBox::Slot().AutoWidth().Padding(4)[
                SNew(SButton)
                .Text(FText::FromString(bUnlocked ? TEXT("Equip") : TEXT("Unlock")))
                .OnClicked(bUnlocked ?
                    FOnClicked::CreateSP(this, &SUnifiedOverlayWidget::OnEquipOperator, Op) :
                    FOnClicked::CreateSP(this, &SUnifiedOverlayWidget::OnUnlockOperator, Op))
            ]
        ];
    }
}

void SUnifiedOverlayWidget::RefreshGadgets()
{
    GadgetOptions.Empty();
    if (!PlayerCharacter.IsValid()) return;
    for (const FString& G : PlayerCharacter->AllGadgets)
        GadgetOptions.Add(MakeShared<FString>(G));
    if (GadgetCombo.IsValid())
    {
        GadgetCombo->RefreshOptions();
        if (GadgetOptions.Num() > 0) GadgetCombo->SetSelectedItem(GadgetOptions[0]);
    }
}

FReply SUnifiedOverlayWidget::OnEquipOperator(FString OperatorName)
{
    if (PlayerCharacter.IsValid()) PlayerCharacter->EquipOperator(OperatorName);
    return FReply::Handled();
}

FReply SUnifiedOverlayWidget::OnUnlockOperator(FString OperatorName)
{
    if (PlayerCharacter.IsValid())
    {
        if (PlayerCharacter->TryUnlockOperator(OperatorName))
        {
            if (ProfileStatusText.IsValid())
                ProfileStatusText->SetText(FText::FromString(OperatorName + TEXT(" unlocked!")));
            RefreshOperatorList();
        }
        else if (ProfileStatusText.IsValid())
        {
            ProfileStatusText->SetText(FText::FromString(TEXT("Not enough currency")));
        }
    }
    return FReply::Handled();
}

TSharedRef<SWidget> SUnifiedOverlayWidget::MakeGadgetItemWidget(TSharedPtr<FString> InItem)
{
    return SNew(STextBlock).Text(FText::FromString(InItem.IsValid() ? *InItem : TEXT("Invalid")));
}

void SUnifiedOverlayWidget::OnGadgetSelected(TSharedPtr<FString> NewSelection, ESelectInfo::Type)
{
    if (PlayerCharacter.IsValid() && NewSelection.IsValid())
        PlayerCharacter->EquipGadget(*NewSelection.Get());
}
