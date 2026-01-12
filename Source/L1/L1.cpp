// Copyright Epic Games, Inc. All Rights Reserved.

#include "L1.h"
#include "Modules/ModuleManager.h"
#include "LLogChannels.h"

class FLGameModule : public FDefaultGameModuleImpl
{
	virtual void StartupModule() override
	{
		UE_LOG(LCustom, Warning, TEXT("L1 module has started!"));
	}

	virtual void ShutdownModule() override
	{
		UE_LOG(LCustom, Warning, TEXT("L1 module has shut down!"));
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FLGameModule, L1, "L1" );
