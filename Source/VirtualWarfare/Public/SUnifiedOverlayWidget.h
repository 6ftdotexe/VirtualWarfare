#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
class AOperatorCharacter;

/** Pure Slate overlay for operator selection and gadget choice. */
class SUnifiedOverlayWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SUnifiedOverlayWidget) {}
        SLATE_ARGUMENT(TWeakObjectPtr<AOperatorCharacter>, OperatorCharacter)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);
    void RebuildForOperator(AOperatorCharacter* NewOp);

private:
    TWeakObjectPtr<AOperatorCharacter> PlayerCharacter;
    TSharedPtr<class SVerticalBox> OperatorListBox;
    TSharedPtr<class SComboBox<TSharedPtr<FString>>> GadgetCombo;
    TArray<TSharedPtr<FString>> GadgetOptions;
    TSharedPtr<class STextBlock> ProfileStatusText;

    void RefreshOperatorList();
    void RefreshGadgets();
    FReply OnEquipOperator(FString OperatorName);
    FReply OnUnlockOperator(FString OperatorName);
    TSharedRef<SWidget> MakeGadgetItemWidget(TSharedPtr<FString> InItem);
    void OnGadgetSelected(TSharedPtr<FString> NewSelection, ESelectInfo::Type);
};
