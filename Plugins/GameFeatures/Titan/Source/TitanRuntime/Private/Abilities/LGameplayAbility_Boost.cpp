// Copyright Epic Games, Inc. All Rights Reserved.

#include "Abilities/LGameplayAbility_Boost.h"
#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"
#include "Component/LTitanMovementComponent.h"

ULGameplayAbility_Boost::ULGameplayAbility_Boost(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Active while input is held
	ActivationPolicy = ELAbilityActivationPolicy::WhileInputActive;
}

bool ULGameplayAbility_Boost::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// Can only boost if hook is attached
	ULHookComponent* HookComponent = GetHookComponent();
	if (!HookComponent)
	{
		return false;
	}

	return HookComponent->IsRightHookAttached() || HookComponent->IsLeftHookAttached();
}

void ULGameplayAbility_Boost::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ULHookComponent* HookComponent = GetHookComponent();
	ULTitanMovementComponent* MovementComponent = GetTitanMovementComponent();

	if (HookComponent && MovementComponent)
	{
		FVector HookLocation;
		if (HookComponent->GetCurrentHookAttractionLocation(HookLocation))
		{
			MovementComponent->StartBoost(HookLocation);
		}
	}
}

void ULGameplayAbility_Boost::InputReleased(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void ULGameplayAbility_Boost::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	ULTitanMovementComponent* MovementComponent = GetTitanMovementComponent();
	if (MovementComponent)
	{
		MovementComponent->EndBoost();
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
