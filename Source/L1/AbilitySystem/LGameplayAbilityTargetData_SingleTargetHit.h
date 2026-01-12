// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Abilities/GameplayAbilityTargetTypes.h"

#include "LGameplayAbilityTargetData_SingleTargetHit.generated.h"

class FArchive;
struct FGameplayEffectContextHandle;


/** Game-specific additions to SingleTargetHit tracking */
USTRUCT()
struct FLGameplayAbilityTargetData_SingleTargetHit : public FGameplayAbilityTargetData_SingleTargetHit
{
	GENERATED_BODY()

	FLGameplayAbilityTargetData_SingleTargetHit()
		: CartridgeID(-1)
	{
	}

	/** ID to allow the identification of multiple bullets that were part of the same cartridge */
	//Åº¾à Handle ID
	UPROPERTY()
	int32 CartridgeID;
};