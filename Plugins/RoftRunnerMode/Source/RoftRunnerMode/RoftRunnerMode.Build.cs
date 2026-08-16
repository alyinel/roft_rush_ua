using UnrealBuildTool;

public class RoftRunnerMode : ModuleRules
{
    public RoftRunnerMode(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "Mover"
        });

        PrivateDependencyModuleNames.AddRange(new[]
        {
            "DeveloperSettings"
        });
    }
}
