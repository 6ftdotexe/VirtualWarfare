using UnrealBuildTool;
using System.Collections.Generic;

public class VirtualWarfareTarget : TargetRules
{
    public VirtualWarfareTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("VirtualWarfare");
    }
}
