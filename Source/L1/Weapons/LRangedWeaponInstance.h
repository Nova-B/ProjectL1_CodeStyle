// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "LWeaponInstance.h"
#include "LRangedWeaponInstance.generated.h"


/**
 * ULRangedWeaponInstance
 *
 * A piece of equipment representing a ranged weapon spawned and applied to a pawn
 */
UCLASS()
class L1_API ULRangedWeaponInstance : public ULWeaponInstance
{
	GENERATED_BODY()

public:
	ULRangedWeaponInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

public:
	float GetMaxDamageRange() const
	{
		return MaxDamageRange;
	}

	float GetBulletTraceSweepRadius() const
	{
		return BulletTraceSweepRadius;
	}

protected:
	// The maximum distance at which this weapon can deal damage
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Config", meta = (ForceUnits = cm))
	float MaxDamageRange = 25000.0f;

	// The radius for bullet traces sweep spheres (0.0 will result in a line trace)
	// 총알 크기.. 이런것까지
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Config", meta = (ForceUnits = cm))
	float BulletTraceSweepRadius = 0.0f;
};
