// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ActiveGameplayEffectHandle.h"
#include "Engine/DataAsset.h"
#include "AttributeSet.h"
#include "GameplayTagContainer.h"

#include "GameplayAbilitySpecHandle.h"
#include "LAbilitySet.generated.h"

class UObject;
class ULAbilitySystemComponent;
class ULGameplayAbility;

/**
 * FLAbilitySet_GameplayAbility
 *
 *	Data used by the ability set to grant gameplay abilities.
 *	Tag와 Ability를 묶는 용도
 */
USTRUCT(BlueprintType)
struct FLAbilitySet_GameplayAbility
{
	GENERATED_BODY()

public:

	// Gameplay ability to grant.
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<ULGameplayAbility> Ability = nullptr;

	// Tag used to process input for the ability.
	UPROPERTY(EditDefaultsOnly, Meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	// Level of ability to grant. 특정 레벨 이상 사용 가능하다는 키워드
	// Lyra에서는 사용 안하고 있음. 이렇게 사용 가능하다는 것을 보여줌.
	UPROPERTY(EditDefaultsOnly)
	int32 AbilityLevel = 1;
};

/**
 * FLAbilitySet_GrantedHandles
 *
 *	Data used to store handles to what has been granted by the ability set.
 *	능력 여러개를 저장하기 위한 용도
	지울 필요가 있을 때 부여된 능력을 확인하는 용도로도 사용
 */
USTRUCT(BlueprintType)
struct FLAbilitySet_GrantedHandles
{
	GENERATED_BODY()

public:
	void AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle);

	void TakeFromAbilitySystem(ULAbilitySystemComponent* ASC);

protected:

	// Handles to the granted abilities.
	UPROPERTY()
	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;
};

/**
 * 
 */
UCLASS()
class L1_API ULAbilitySet : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	ULAbilitySet(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// Grants the ability set to the specified ability system component.
	// The returned handles can be used later to take away anything that was granted.
	void GiveToAbilitySystem(ULAbilitySystemComponent* ASC, FLAbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject = nullptr) const;

protected:

	// Gameplay abilities to grant when this ability set is granted.
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities", meta = (TitleProperty = Ability))
	TArray<FLAbilitySet_GameplayAbility> GrantedGameplayAbilities;

};
