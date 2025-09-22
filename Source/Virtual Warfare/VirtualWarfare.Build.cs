using UnrealBuildTool;

public class VirtualWarfare : ModuleRules
{
    public VirtualWarfare(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore",
            "AIModule", "NavigationSystem", "GameplayTasks"
        });

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
