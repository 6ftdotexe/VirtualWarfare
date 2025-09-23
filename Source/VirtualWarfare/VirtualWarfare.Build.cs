using UnrealBuildTool;

public class VirtualWarfare : ModuleRules
{
    public VirtualWarfare(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core","CoreUObject","Engine","InputCore","Slate","SlateCore","ApplicationCore","UMG"
        });
        bEnableExceptions = true;
    }
}
