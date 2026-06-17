using UnrealBuildTool;
using System.Collections.Generic;

public class FractureProtocolServerTarget : TargetRules
{
    public FractureProtocolServerTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;

        bUseLoggingInShipping = true;
        bUseChecksInShipping = false;
        bWithServerCode = true;

        ExtraModuleNames.Add("FractureProtocol");
    }
}
