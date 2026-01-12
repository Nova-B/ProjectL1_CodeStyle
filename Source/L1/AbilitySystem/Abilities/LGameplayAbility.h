// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "LGameplayAbility.generated.h"

class ULAbilityCost;
class ALPlayerController;

/**
 * ELAbilityActivationPolicy
 *
 *	Defines how an ability is meant to activate.
 */
UENUM(BlueprintType)
enum class ELAbilityActivationPolicy : uint8
{
	// Try to activate the ability when the input is triggered.
	// 누른 순간
	OnInputTriggered,

	// Continually try to activate the ability while the input is active.
	// 누르고 있을 때
	WhileInputActive,

	// Try to activate the ability when an avatar is assigned.
	// Passive 스킬 용도 가능
	OnSpawn
};

/**
 * 
 */
UCLASS()
class L1_API ULGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:
	ULGameplayAbility(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	ELAbilityActivationPolicy GetActivationPolicy() const { return ActivationPolicy; }

	UFUNCTION(BlueprintCallable)
	ALPlayerController* GetLPlayerControllerFromActorInfo() const;

	UFUNCTION(BlueprintCallable)
	ULocalPlayer* GetLLocalPlayerFromActorInfo() const;

protected:
	//~UGameplayAbility interface
	virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;
	//~End of UGameplayAbility interface

protected:

	// Additional costs that must be paid to activate this ability
	UPROPERTY(EditDefaultsOnly, Instanced, Category = Costs)
	TArray<TObjectPtr<ULAbilityCost>> AdditionalCosts;

	// Defines how this ability is meant to activate.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "L|Ability Activation")
	ELAbilityActivationPolicy ActivationPolicy;
};
