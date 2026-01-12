// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularPlayerController.h"
#include "CommonPlayerController.h"
#include "LPlayerController.generated.h"

class ALPlayerState;
class ULAbilitySystemComponent;

/**
 * 
 */
UCLASS()
class L1_API ALPlayerController : public ACommonPlayerController
{
	GENERATED_BODY()
public:
	ALPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	UFUNCTION(BlueprintCallable, Category = "L|PlayerController")
	ALPlayerState* GetLPlayerState() const;

	UFUNCTION(BlueprintCallable, Category = "L|PlayerController")
	ULAbilitySystemComponent* GetLAbilitySystemComponent() const;

	//~APlayerController interface
	
	//Input 처리가 끝난 후에 호출되는 함수
	virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;
	
	//~End of APlayerController interface
};
