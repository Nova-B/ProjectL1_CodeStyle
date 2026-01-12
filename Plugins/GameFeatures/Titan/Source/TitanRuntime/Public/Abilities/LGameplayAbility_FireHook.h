// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/LGameplayAbility_HookBase.h"
#include "LGameplayAbility_FireHook.generated.h"

/**
 * ULGameplayAbility_FireHook - Fires a hook (left or right)
 * Fires hook on input press, releases hook on input release
 */
UCLASS()
class TITANRUNTIME_API ULGameplayAbility_FireHook : public ULGameplayAbility_HookBase
{
	GENERATED_BODY()

public:
	ULGameplayAbility_FireHook(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	/** Called when input is released - directly from AbilitySpecInputReleased */
	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo) override;

protected:
	/** Whether this is right hook (true) or left hook (false) */
	UPROPERTY(EditDefaultsOnly, Category = "Hook")
	bool bIsRightHook = true;
};
