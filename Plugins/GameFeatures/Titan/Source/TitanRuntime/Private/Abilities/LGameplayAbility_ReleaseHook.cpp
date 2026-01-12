// Copyright Epic Games, Inc. All Rights Reserved.

#include "Abilities/LGameplayAbility_ReleaseHook.h"
#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"

ULGameplayAbility_ReleaseHook::ULGameplayAbility_ReleaseHook(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Instant activation when input is triggered
	ActivationPolicy = ELAbilityActivationPolicy::OnInputTriggered;
}

void ULGameplayAbility_ReleaseHook::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ALTitanCharacter* TitanCharacter = GetTitanCharacter();
	if (TitanCharacter)
	{
		TitanCharacter->ReleaseHook(bIsRightHook);
	}

	// End ability immediately after releasing
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
