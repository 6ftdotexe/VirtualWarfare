#include "VirtualWarfareGameMode.h"
#include "OperatorCharacter.h"

AVirtualWarfareGameMode::AVirtualWarfareGameMode()
{
    DefaultPawnClass = AOperatorCharacter::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}
