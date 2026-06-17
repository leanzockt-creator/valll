using UnrealBuildTool;

public class FractureProtocol : ModuleRules
{
    public FractureProtocol(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "NetCore",
            "Networking",
            "OnlineSubsystem",
            "OnlineSubsystemUtils",
            "EnhancedInput",
            "GameplayAbilities",
            "GameplayTags",
            "GameplayTasks",
            "Niagara",
            "UMG"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Slate",
            "SlateCore",
            "AIModule"
        });

        if (Target.Type == TargetType.Server)
        {
            PublicDefinitions.Add("FP_DEDICATED_SERVER=1");
        }
        else
        {
            PublicDefinitions.Add("FP_DEDICATED_SERVER=0");
        }
    }
}
