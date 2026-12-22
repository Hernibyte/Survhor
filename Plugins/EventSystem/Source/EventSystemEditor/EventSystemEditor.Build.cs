using UnrealBuildTool;

public class EventSystemEditor : ModuleRules
{
    public EventSystemEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "Engine",
                "GameplayTags",
                "EventSystem",
                "Slate",
                "SlateCore",
                "UnrealEd",
                "WorkspaceMenuStructure"
            }
        );
    }
}