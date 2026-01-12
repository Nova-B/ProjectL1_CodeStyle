// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameplayCueManager.h"
#include "LGameplayCueManager.generated.h"

class FString;
class UClass;
class UObject;
class UWorld;
struct FObjectKey;

/**
 * ULGameplayCueManager
 *
 * Game-specific manager for gameplay cues
 */
UCLASS()
class L1_API ULGameplayCueManager : public UGameplayCueManager
{
	GENERATED_BODY()
public:
	ULGameplayCueManager(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	static ULGameplayCueManager* Get();

	// Updates the bundles for the singular gameplay cue primary asset
	void RefreshGameplayCuePrimaryAsset();
};
