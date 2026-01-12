// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/LGameplayAbility_HookBase.h"
#include "LGameplayAbility_ReleaseHook.generated.h"

/**
 * ULGameplayAbility_ReleaseHook - Releases a hook (left or right)
 * Instant activation, triggers hook release through component
 */
UCLASS()
class TITANRUNTIME_API ULGameplayAbility_ReleaseHook : public ULGameplayAbility_HookBase
{
	GENERATED_BODY()

public:
	ULGameplayAbility_ReleaseHook(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

protected:
	/** Whether this is right hook (true) or left hook (false) */
	UPROPERTY(EditDefaultsOnly, Category = "Hook")
	bool bIsRightHook = true;
};
