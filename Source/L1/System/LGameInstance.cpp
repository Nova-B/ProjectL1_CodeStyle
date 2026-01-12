// Fill out your copyright notice in the Description page of Project Settings.


#include "LGameInstance.h"
#include "Components/GameFrameworkComponentManager.h"
#include "LGameplayTags.h"

ULGameInstance::ULGameInstance(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void ULGameInstance::Init()
{
	Super::Init();

	// Register our custom init states
	// 공식문서에 따르면 RegisterInitState는 Init에서 호출해야 한다. 
	//https://dev.epicgames.com/documentation/ko-kr/unreal-engine/game-framework-component-manager-in-unreal-engine
	UGameFrameworkComponentManager* ComponentManager = GetSubsystem<UGameFrameworkComponentManager>(this);

	if (ensure(ComponentManager))
	{
		ComponentManager->RegisterInitState(LGameplayTags::InitState_Spawned, false, FGameplayTag());
		ComponentManager->RegisterInitState(LGameplayTags::InitState_DataAvailable, false, LGameplayTags::InitState_Spawned);
		ComponentManager->RegisterInitState(LGameplayTags::InitState_DataInitialized, false, LGameplayTags::InitState_DataAvailable);
		ComponentManager->RegisterInitState(LGameplayTags::InitState_GameplayReady, false, LGameplayTags::InitState_DataInitialized);
	}
}

void ULGameInstance::Shutdown()
{
	Super::Shutdown();
}
