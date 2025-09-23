#include "ProfileManager.h"
#include "PlayerProfile.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

void UProfileManager::CreateProfile(const FString& Name)
{
    UPlayerProfile* NewProfile = NewObject<UPlayerProfile>(this);
    NewProfile->ProfileName = Name;
    Profiles.Add(NewProfile);
    SetActiveProfile(NewProfile);
}

void UProfileManager::SetActiveProfile(UPlayerProfile* Profile)
{
    ActiveProfile = Profile;
}

void UProfileManager::SaveProfiles()
{
    const FString SavePath = FPaths::ProjectSavedDir() / TEXT("Profiles.txt");
    FString Out;
    for (UPlayerProfile* P : Profiles)
    {
        if (!P) continue;
        Out += P->ProfileName + TEXT("\n");
    }
    FFileHelper::SaveStringToFile(Out, *SavePath);
}

void UProfileManager::LoadProfiles()
{
    const FString SavePath = FPaths::ProjectSavedDir() / TEXT("Profiles.txt");
    FString In;
    if (FFileHelper::LoadFileToString(In, *SavePath))
    {
        TArray<FString> Lines;
        In.ParseIntoArrayLines(Lines);
        for (const FString& L : Lines)
        {
            const FString Name = L.TrimStartEnd();
            if (!Name.IsEmpty()) CreateProfile(Name);
        }
    }
    if (Profiles.Num() == 0) CreateProfile(TEXT("Default"));
}
