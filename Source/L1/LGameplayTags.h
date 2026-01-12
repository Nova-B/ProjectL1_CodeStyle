// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"


namespace LGameplayTags
{
	L1_API	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString = false);

	// GameplayTags

	//InitState
	L1_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_Spawned);
	L1_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataAvailable);
	L1_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_DataInitialized);
	L1_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InitState_GameplayReady);

	//Input
	L1_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
	L1_API	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look_Mouse);
}