// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/LActivatableWidget.h"
#include "LHUDLayout.generated.h"

/**
 * 
 */
UCLASS(Abstract, BlueprintType, Blueprintable, Meta = (DisplayName = "HUD Layout", Category = "L|HUD"))
class L1_API ULHUDLayout : public ULActivatableWidget
{
	GENERATED_BODY()
public:
	ULHUDLayout(const FObjectInitializer& ObjectInitializer);
};
