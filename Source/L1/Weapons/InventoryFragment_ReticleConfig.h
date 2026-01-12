// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Inventory/LInventoryItemDefinition.h"
#include "InventoryFragment_ReticleConfig.generated.h"

class ULReticleWidgetBase;
class UObject;
/**
 *
 */
UCLASS()
class L1_API UInventoryFragment_ReticleConfig : public ULInventoryItemFragment
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Reticle)
	TArray<TSubclassOf<ULReticleWidgetBase>> ReticleWidgets;
};