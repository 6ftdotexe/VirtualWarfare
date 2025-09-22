#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MyHUD.generated.h"

UCLASS()
class VIRTUALWARFARE_API AMyHUD : public AHUD
{
    GENERATED_BODY()
protected:
    virtual void DrawHUD() override;
};
