// Fill out your copyright notice in the Description page of Project Settings.


#include "LGameState.h"
#include "LExperienceManagerComponent.h"

ALGameState::ALGameState(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	ExperienceManagerComponent = CreateDefaultSubobject<ULExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
}
