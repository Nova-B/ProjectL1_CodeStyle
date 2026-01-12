// Copyright Epic Games, Inc. All Rights Reserved.

#include "Abilities/LGameplayAbility_ToggleSmartAim.h"
#include "Component/LHookComponent.h"

ULGameplayAbility_ToggleSmartAim::ULGameplayAbility_ToggleSmartAim(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Active while input is held
	ActivationPolicy = ELAbilityActivationPolicy::WhileInputActive;
}

void ULGameplayAbility_ToggleSmartAim::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ULHookComponent* HookComponent = GetHookComponent();
	if (HookComponent)
	{
		HookComponent->SetSmartAiming(true);
	}
}

void ULGameplayAbility_ToggleSmartAim::InputReleased(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void ULGameplayAbility_ToggleSmartAim::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	ULHookComponent* HookComponent = GetHookComponent();
	if (HookComponent)
	{
		HookComponent->SetSmartAiming(false);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
