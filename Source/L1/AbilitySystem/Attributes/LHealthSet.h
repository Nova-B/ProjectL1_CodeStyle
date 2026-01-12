// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"
#include "LAttributeSet.h"

#include "LHealthSet.generated.h"

class UObject;

/**
 * 
 */
UCLASS()
class L1_API ULHealthSet : public ULAttributeSet
{
	GENERATED_BODY()
public:
	ULHealthSet();

	ATTRIBUTE_ACCESSORS(ULHealthSet, Health);
	ATTRIBUTE_ACCESSORS(ULHealthSet, MaxHealth);
	ATTRIBUTE_ACCESSORS(ULHealthSet, Healing);

protected:
	virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

private:

	//FGameplayAttributeData 내부 float 변수 2개
	//BaseValue와 버프 등에 의해 달라진 CurrentValue를 가지고 있다.

	// The current health attribute.  The health will be capped by the max health attribute.  Health is hidden from modifiers so only executions can modify it.
	UPROPERTY(BlueprintReadOnly, Category = "L|Health", Meta = (HideFromModifiers, AllowPrivateAccess = true))
	FGameplayAttributeData Health;

	// The current max health attribute.  Max health is an attribute since gameplay effects can modify it.
	UPROPERTY(BlueprintReadOnly, Category = "L|Health", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData MaxHealth;

	// Incoming healing. This is mapped directly to +Health
	UPROPERTY(BlueprintReadOnly, Category = "L|Health", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData Healing;
};
