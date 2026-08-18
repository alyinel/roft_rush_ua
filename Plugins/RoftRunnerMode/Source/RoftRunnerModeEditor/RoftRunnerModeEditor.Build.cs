using UnrealBuildTool;

public class RoftRunnerModeEditor : ModuleRules
{
    public RoftRunnerModeEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "UnrealEd",
            "RoftRunnerMode"
        });
    }
}
