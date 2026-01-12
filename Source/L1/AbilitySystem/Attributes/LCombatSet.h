// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "LAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "LCombatSet.generated.h"

/**
 * 전투 관련 AttributeSet 클래스
 */
UCLASS()
class L1_API ULCombatSet : public ULAttributeSet
{
	GENERATED_BODY()
public:
	ULCombatSet();

	ATTRIBUTE_ACCESSORS(ULCombatSet, BaseHeal);

	UPROPERTY(BlueprintReadOnly, Category = "L|Combat")
	FGameplayAttributeData BaseHeal;
};
