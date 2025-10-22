// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Genshin : ModuleRules
{
	public Genshin(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"UMG",
			"Slate",
			"SlateCore",
			"NavigationSystem",
			"AIModule",
			"Niagara",
			"PhysicsCore",
			"Json"
		});
	}
}
