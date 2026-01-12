// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class L1 : ModuleRules
{
	public L1(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(
            new string[] {
                "L1"
            }
        );

        PrivateIncludePaths.AddRange(
            new string[] {
            }
        );

        PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			//GAS
			"GameplayTags",
            "GameplayTasks",
            "GameplayAbilities",
			//GameFeature
			"ModularGameplay",
            "GameFeatures",
            "ModularGameplayActors",
			//Input
			"InputCore",
            "EnhancedInput",

			"CommonUser",

			//UI
			"UMG",
            "CommonUI",
			"CommonGame",
            "UIExtension",
				//slate
			"Slate",
            "SlateCore",

			//Net Serialization
			"NetCore",
            "ReplicationGraph",


            "GameplayMessageRuntime"

        });

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
