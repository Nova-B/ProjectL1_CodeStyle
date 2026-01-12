// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "LHealExecution.generated.h"

/**
 * 이 UObject 상속을 통해 복잡한 속성 계산이 가능하다
 */
UCLASS()
class L1_API ULHealExecution : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
public:
	ULHealExecution();

protected:
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;
};
