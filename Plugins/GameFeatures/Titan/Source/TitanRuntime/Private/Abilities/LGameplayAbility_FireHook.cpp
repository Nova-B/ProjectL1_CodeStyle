// Copyright Epic Games, Inc. All Rights Reserved.

#include "Abilities/LGameplayAbility_FireHook.h"
#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"

ULGameplayAbility_FireHook::ULGameplayAbility_FireHook(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Instant activation when input is triggered
	ActivationPolicy = ELAbilityActivationPolicy::OnInputTriggered;
}

void ULGameplayAbility_FireHook::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	/*ALTitanCharacter* TitanCharacter = GetTitanCharacter();
	if (TitanCharacter)
	{
		TitanCharacter->FireHook(bIsRightHook);
	}*/

	// Ability stays active until InputReleased is called
}

void ULGameplayAbility_FireHook::InputReleased(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	ALTitanCharacter* TitanCharacter = GetTitanCharacter();
	if (TitanCharacter)
	{
		TitanCharacter->ReleaseHook(bIsRightHook);
	}

	// End ability after releasing hook
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
