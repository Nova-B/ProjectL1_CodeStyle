// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TitanRuntime : ModuleRules
{
	public TitanRuntime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(
			new string[] {
				"Titan"
			}
			);

		PrivateIncludePaths.AddRange(
			new string[] {
			}
			);

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"EnhancedInput",

				// GAS
				"GameplayTags",
				"GameplayTasks",
				"GameplayAbilities",

				// GameFeature
				"ModularGameplay",
				"GameFeatures",
				"ModularGameplayActors",

				// L1 Main Module
				"L1",

				// Physics/Components
				"CableComponent",
			}
			);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Slate",
				"SlateCore",
				"UMG",
				"CommonUI",
			}
			);

		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
			}
			);
	}
}
