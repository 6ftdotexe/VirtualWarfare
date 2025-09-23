#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VirtualWarfareGameMode.generated.h"

/** Minimal GameMode that spawns OperatorCharacter by default. */
UCLASS()
class VIRTUALWARFARE_API AVirtualWarfareGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AVirtualWarfareGameMode();
};
