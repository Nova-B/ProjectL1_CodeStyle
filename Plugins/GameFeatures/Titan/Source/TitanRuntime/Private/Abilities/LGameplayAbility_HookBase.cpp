// Copyright Epic Games, Inc. All Rights Reserved.

#include "Abilities/LGameplayAbility_HookBase.h"
#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"
#include "Component/LTitanMovementComponent.h"

ULGameplayAbility_HookBase::ULGameplayAbility_HookBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

ALTitanCharacter* ULGameplayAbility_HookBase::GetTitanCharacter() const
{
	const FGameplayAbilityActorInfo* ActorInfo = GetCurrentActorInfo();
	if (!ActorInfo)
	{
		return nullptr;
	}

	return Cast<ALTitanCharacter>(ActorInfo->AvatarActor.Get());
}

ULHookComponent* ULGameplayAbility_HookBase::GetHookComponent() const
{
	ALTitanCharacter* TitanCharacter = GetTitanCharacter();
	if (!TitanCharacter)
	{
		return nullptr;
	}

	return TitanCharacter->GetHookComponent();
}

ULTitanMovementComponent* ULGameplayAbility_HookBase::GetTitanMovementComponent() const
{
	ALTitanCharacter* TitanCharacter = GetTitanCharacter();
	if (!TitanCharacter)
	{
		return nullptr;
	}

	return TitanCharacter->GetTitanMovementComponent();
}
