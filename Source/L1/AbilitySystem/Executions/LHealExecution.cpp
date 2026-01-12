// Fill out your copyright notice in the Description page of Project Settings.


#include "LHealExecution.h"
#include "AbilitySystem/Attributes/LHealthSet.h"
#include "AbilitySystem/Attributes/LCombatSet.h"

struct FHealStatics
{
	//class 멤버 포인터와 비슷
	FGameplayEffectAttributeCaptureDefinition BaseHealDef;

	FHealStatics()
	{
		BaseHealDef = FGameplayEffectAttributeCaptureDefinition(ULCombatSet::GetBaseHealAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
	}
};

static FHealStatics& HealStatics()
{
	//static 한 번만 생성하고 재사용
	static FHealStatics Statics;
	return Statics;
}

ULHealExecution::ULHealExecution()
{
	//내부에 배열로 되어 있으며, Capture를 통해 Attribute 속성을 저장
	RelevantAttributesToCapture.Add(HealStatics().BaseHealDef);
}

void ULHealExecution::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//FGameplayEffectSpec은 GameplayEffect의 handle
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	float BaseHeal = 0.0f;
	{
		FAggregatorEvaluateParameters EvaluateParameters;

		//ULCombatSet CDO는 5가 초기 값인데, BP에서 10을 할당하면 15가 되어 BaseHeal에 저장됨
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(HealStatics().BaseHealDef, EvaluateParameters, BaseHeal);
	}

	const float HealingDone = FMath::Max(0.0f, BaseHeal);

	if (HealingDone > 0.0f)
	{
		// Apply a healing modifier, this gets turned into + health on the target
		// Healing 속성에다 BaseHeal 만큼의 값을 더해준다
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(ULHealthSet::GetHealingAttribute(), EGameplayModOp::Additive, HealingDone));
	}
}
