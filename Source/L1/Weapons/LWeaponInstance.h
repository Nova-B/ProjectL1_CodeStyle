// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Equipment/LEquipmentInstance.h"
#include "Cosmetics/LCosmeticAnimationTypes.h"
#include "LWeaponInstance.generated.h"


/**
 * ULWeaponInstance
 *
 * A piece of equipment representing a weapon spawned and applied to a pawn
 */
UCLASS()
class L1_API ULWeaponInstance : public ULEquipmentInstance
{
	GENERATED_BODY()

public:
	ULWeaponInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animation)
	FLAnimLayerSelectionSet EquippedAnimSet;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animation)
	FLAnimLayerSelectionSet UneuippedAnimSet;

	// Choose the best layer from EquippedAnimSet or UneuippedAnimSet based on the specified gameplay tags
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = Animation)
	TSubclassOf<UAnimInstance> PickBestAnimLayer(bool bEquipped, const FGameplayTagContainer& CosmeticTags) const;
};
