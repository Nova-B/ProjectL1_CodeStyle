// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/LGameplayAbility_HookBase.h"
#include "LGameplayAbility_ToggleSmartAim.generated.h"

/**
 * ULGameplayAbility_ToggleSmartAim - Toggle smart aim mode
 * Activates while input is held, enables smart aim targeting
 */
UCLASS()
class TITANRUNTIME_API ULGameplayAbility_ToggleSmartAim : public ULGameplayAbility_HookBase
{
	GENERATED_BODY()

public:
	ULGameplayAbility_ToggleSmartAim(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo) override;

protected:
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility, bool bWasCancelled) override;
};
