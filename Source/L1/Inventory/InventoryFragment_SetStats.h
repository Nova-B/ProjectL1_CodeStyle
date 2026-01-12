// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameplayTagContainer.h"
#include "Inventory/LInventoryItemDefinition.h"

#include "InventoryFragment_SetStats.generated.h"

class ULInventoryItemInstance;
class UObject;

struct FGameplayTag;

/**
 * 
 */
UCLASS()
class L1_API UInventoryFragment_SetStats : public ULInventoryItemFragment
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, Category = Equipment)
	TMap<FGameplayTag, int32> InitialItemStats;

public:
	virtual void OnInstanceCreated(ULInventoryItemInstance* Instance) const override;

	int32 GetItemStatByTag(FGameplayTag Tag) const;
};
