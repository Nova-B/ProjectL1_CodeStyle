// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/LGameplayAbility.h"
#include "LGameplayAbility_FromEquipment.generated.h"

class ULEquipmentInstance;
class ULInventoryItemInstance;

/**
 * 
 */
UCLASS()
class L1_API ULGameplayAbility_FromEquipment : public ULGameplayAbility
{
	GENERATED_BODY()
	
public:
	ULGameplayAbility_FromEquipment(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category = "L|Ability")
	ULEquipmentInstance* GetAssociatedEquipment() const;

	UFUNCTION(BlueprintCallable, Category = "L|Ability")
	ULInventoryItemInstance* GetAssociatedItem() const;
};
