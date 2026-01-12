// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LGameState.generated.h"

class ULExperienceManagerComponent;
/**
 * 
 */
UCLASS()
class L1_API ALGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	ALGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

private:
	// Handles loading and managing the current gameplay experience
	UPROPERTY()
	TObjectPtr<ULExperienceManagerComponent> ExperienceManagerComponent;
};
