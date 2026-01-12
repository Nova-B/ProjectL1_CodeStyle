// Copyright Epic Games, Inc. All Rights Reserved.

#include "TitanGameplayTags.h"

namespace TitanGameplayTags
{
	// Input Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hook_FireLeft, "InputTag.Hook.FireLeft", "Fire left hook input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hook_FireRight, "InputTag.Hook.FireRight", "Fire right hook input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hook_ReleaseLeft, "InputTag.Hook.ReleaseLeft", "Release left hook input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hook_ReleaseRight, "InputTag.Hook.ReleaseRight", "Release right hook input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hook_SmartAim, "InputTag.Hook.SmartAim", "Toggle smart aim input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Hook_Boost, "InputTag.Hook.Boost", "Boost input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_UI_Inventory, "InputTag.UI.Inventory", "Toggle Inventory UI");

	// Ability Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Hook_FireLeft, "Ability.Hook.FireLeft", "Fire left hook ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Hook_FireRight, "Ability.Hook.FireRight", "Fire right hook ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Hook_ReleaseLeft, "Ability.Hook.ReleaseLeft", "Release left hook ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Hook_ReleaseRight, "Ability.Hook.ReleaseRight", "Release right hook ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Hook_SmartAim, "Ability.Hook.SmartAim", "Smart aim ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Hook_Boost, "Ability.Hook.Boost", "Boost ability");

	// State Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Hook_LeftAttached, "State.Hook.LeftAttached", "Left hook is attached");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Hook_RightAttached, "State.Hook.RightAttached", "Right hook is attached");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Hook_SmartAiming, "State.Hook.SmartAiming", "Smart aim is active");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Hook_Boosting, "State.Hook.Boosting", "Boosting is active");

	// GameplayEvent Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_Release_LeftHook, "GameplayEvent.Release.LeftHook", "Event triggered when left hook is released");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_Release_RightHook, "GameplayEvent.Release.RightHook", "Event triggered when right hook is released");

	//Message Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Message_UI_InventoryInit, "Message.UI.InventoryInit", "Message when UI Inventory Enabled");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Message_UI_EquipmentInit, "Message.UI.EquipmentInit", "Message when UI Equipment Enabled");
}
