// Sarillo Creative Co.

using UnrealBuildTool;

public class Proto : ModuleRules
{
	public Proto(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(new string[]
		{
			"Proto"
		});
	
		PublicDependencyModuleNames.AddRange(new string[]
		{ 
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags",
			"GameplayTasks",
			"GameplayAbilities",
			"SlateCore",
			"Slate",
			"UMG",
			"AIModule",
			"NavigationSystem",
			"AssetRegistry",
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}
