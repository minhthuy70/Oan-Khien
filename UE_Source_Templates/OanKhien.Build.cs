using UnrealBuildTool;

public class OanKhien : ModuleRules
{
	public OanKhien(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"PhysicsCore",
			"UMG",
			"Slate",
			"SlateCore"
		});
	}
}
