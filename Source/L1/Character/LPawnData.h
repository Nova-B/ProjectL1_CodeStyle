// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Engine/DataAsset.h"
#include "LPawnData.generated.h"

class APawn;
class ULCameraMode;
class ULInputConfig;
class ULAbilitySet;


/**
 * ULPawnData
 *
 *	Non-mutable data asset that contains properties used to define a pawn.
 */
UCLASS()
class L1_API ULPawnData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	ULPawnData(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

public:
	// Class to instantiate for this pawn (should usually derive from ALyraPawn or ALyraCharacter).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "L|Pawn")
	TSubclassOf<APawn> PawnClass;

	// Default camera mode used by player controlled pawns.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "L|Camera")
	TSubclassOf<ULCameraMode> DefaultCameraMode;

	// Input configuration used by player controlled pawns to create input mappings and bind input actions.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "L|Input")
	TObjectPtr<ULInputConfig> InputConfig;

	// Ability sets to grant to this pawn's ability system.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "L|Abilities")
	TArray<TObjectPtr<ULAbilitySet>> AbilitySets;
};
