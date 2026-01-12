// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/LGameplayAbility.h"
#include "LAbilityCost.h"
#include "Player/LPlayerController.h"
#include "LGameplayAbility.h"

ULGameplayAbility::ULGameplayAbility(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	ActivationPolicy = ELAbilityActivationPolicy::OnInputTriggered;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

ALPlayerController* ULGameplayAbility::GetLPlayerControllerFromActorInfo() const
{
	return CurrentActorInfo ? Cast<ALPlayerController>(CurrentActorInfo->PlayerController) : nullptr;
}

ULocalPlayer* ULGameplayAbility::GetLLocalPlayerFromActorInfo() const
{
	return GetLPlayerControllerFromActorInfo() ? GetLPlayerControllerFromActorInfo()->GetLocalPlayer() : nullptr;
}

bool ULGameplayAbility::CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags) || !ActorInfo)
	{
		return false;
	}

	for (const TObjectPtr<ULAbilityCost>& AdditionalCost : AdditionalCosts)
	{
		if (AdditionalCost != nullptr)
		{
			if (!AdditionalCost->CheckCost(this, Handle, ActorInfo, OptionalRelevantTags))
			{
				return false;
			}
		}
	}

	return true;
}

void ULGameplayAbility::ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	Super::ApplyCost(Handle, ActorInfo, ActivationInfo);

	check(ActorInfo);

	for (const TObjectPtr<ULAbilityCost>& AdditionalCost : AdditionalCosts)
	{
		if (AdditionalCost != nullptr)
		{
			AdditionalCost->ApplyCost(this, Handle, ActorInfo, ActivationInfo);
		}
	}
}
