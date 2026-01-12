// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CommonGameInstance.h"
#include "LGameInstance.generated.h"

class UObject;

/**
 * 
 */
UCLASS()
class L1_API ULGameInstance : public UCommonGameInstance
{
	GENERATED_BODY()

public:
	ULGameInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
protected:
	virtual void Init() override;
	virtual void Shutdown() override;
};
