// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CommonUserWidget.h"
#include "LReticleWidgetBase.generated.h"

class ULWeaponInstance;
class ULInventoryItemInstance;
class UOject;
/**
 * 
 */
UCLASS(Abstract)
class L1_API ULReticleWidgetBase : public UCommonUserWidget
{
	GENERATED_BODY()
public:
	ULReticleWidgetBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//BP에서 Tick으로 호출되는데 이것도 delegate로 바꾸면 좋을듯(W_AmmoCounter_Pistol)
	UFUNCTION(BlueprintImplementableEvent)
	void OnWeaponInitialized();

	UFUNCTION(BlueprintCallable)
	void InitializeFromWeapon(ULWeaponInstance* InWeapon);

protected:
	//상태 추적용 캐싱
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ULWeaponInstance> WeaponInstance;

	//InventoryInstance가 있어야 Reticle Fragment에 접근할 수 있다
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ULInventoryItemInstance> InventoryInstance;
};
