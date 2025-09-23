#include "PlayerProfile.h"
#include "PlayerSettings.h"
#include "TutorialProgression.h"

UPlayerProfile::UPlayerProfile()
{
    Settings = NewObject<UPlayerSettings>(this);
    TutorialProgress = NewObject<UTutorialProgression>(this);
}
