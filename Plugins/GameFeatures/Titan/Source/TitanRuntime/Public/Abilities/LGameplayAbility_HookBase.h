// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/LGameplayAbility.h"
#include "LGameplayAbility_HookBase.generated.h"

class ALTitanCharacter;
class ULHookComponent;
class ULTitanMovementComponent;

/**
 * ULGameplayAbility_HookBase - Base class for all Titan hook abilities
 * Provides common helper functions for accessing Titan character components
 */
UCLASS(Abstract)
class TITANRUNTIME_API ULGameplayAbility_HookBase : public ULGameplayAbility
{
	GENERATED_BODY()

public:
	ULGameplayAbility_HookBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	//~ Helper Functions
	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	ALTitanCharacter* GetTitanCharacter() const;

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	ULHookComponent* GetHookComponent() const;

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	ULTitanMovementComponent* GetTitanMovementComponent() const;
};
