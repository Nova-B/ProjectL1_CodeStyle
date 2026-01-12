// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ModularPlayerController.h"

#include "CommonPlayerController.generated.h"

class UObject;

/**
 * 
 */
UCLASS(config = Game)
class COMMONGAME_API ACommonPlayerController : public AModularPlayerController
{
	GENERATED_BODY()
public:
	ACommonPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//Called after this PlayerController's viewport/net connection is associated with this player controller
	virtual void ReceivedPlayer() override;

};
