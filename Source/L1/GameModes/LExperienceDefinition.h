// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Engine/DataAsset.h"
#include "LExperienceDefinition.generated.h"

class ULPawnData;
class UGameFeatureAction;
class ULExperienceActionSet;

/**
 * 
 */
UCLASS()
class L1_API ULExperienceDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	ULExperienceDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

#if WITH_EDITORONLY_DATA
	virtual void UpdateAssetBundleData() override;
#endif

public:
	/** The default pawn class to spawn for players */
	//@TODO: Make soft?
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	TObjectPtr<const ULPawnData> DefaultPawnData;

	// List of Game Feature Plugins this experience wants to have active
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	TArray<FString> GameFeaturesToEnable;

	// List of actions to perform as this experience is loaded/activated/deactivated/unloaded
	UPROPERTY(EditDefaultsOnly, Instanced, Category = "Actions")
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	// List of additional action sets to compose into this experience
	// 예를 들어 FPS 모드 용 ActionSet, TPS 모드 용 ActionSet 등으로 나뉜 Wrapping ActionSet
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	TArray<TObjectPtr<ULExperienceActionSet>> ActionSets;
};
