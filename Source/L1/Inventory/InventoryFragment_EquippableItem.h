// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "LInventoryItemDefinition.h"
#include "Templates/SubclassOf.h"

#include "InventoryFragment_EquippableItem.generated.h"

class ULEquipmentDefinition;
class UObject;

UCLASS()
class UInventoryFragment_EquippableItem : public ULInventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = L)
	TSubclassOf<ULEquipmentDefinition> EquipmentDefinition;
};