// Fill out your copyright notice in the Description page of Project Settings.


#include "ModularPlayerController.h"
#include "Components/GameFrameworkComponentManager.h"


void AModularPlayerController::PreInitializeComponents()
{
	Super::PreInitializeComponents();

	UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
}

void AModularPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	//순서를 지켜야 한다.
	UGameFrameworkComponentManager::RemoveGameFrameworkComponentReceiver(this);

	Super::EndPlay(EndPlayReason);
}
