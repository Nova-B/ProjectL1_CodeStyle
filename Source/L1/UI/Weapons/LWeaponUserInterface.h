// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CommonUserWidget.h"
#include "LWeaponUserInterface.generated.h"

class UObject;
class ULWeaponInstance;
/**
 * 
 */
UCLASS()
class L1_API ULWeaponUserInterface : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	ULWeaponUserInterface(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent)
	void OnWeaponChanged(ULWeaponInstance* OldWeapon, ULWeaponInstance* NewWeapon);

private:
	UPROPERTY(Transient)
	TObjectPtr<ULWeaponInstance> CurrentInstance;
};
