// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameplayTagContainer.h"
#include "UObject/SoftObjectPtr.h"

#include "LMappableConfigPair.generated.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

class UPlayerMappableInputConfig;

/** A container to organize potentially unloaded player mappable configs to their CommonUI input type */
USTRUCT(BlueprintType)
struct FLMappableConfigPair
{
	GENERATED_BODY()

	FLMappableConfigPair() = default;

	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UPlayerMappableInputConfig> Config;

	/** If true, then this input config will be activated when it's associated Game Feature is activated.
	 * This is normally the desirable behavior
	 */
	UPROPERTY(EditAnywhere)
	bool bShouldActivateAutomatically = true;

	/**
	 * Registers the given config mapping with the local settings
	 */
	static bool RegisterPair(const FLMappableConfigPair& Pair);

	/**
	 * Unregisters the given config mapping with the local settings
	 */
	static void UnregisterPair(const FLMappableConfigPair& Pair);
};

PRAGMA_ENABLE_DEPRECATION_WARNINGS