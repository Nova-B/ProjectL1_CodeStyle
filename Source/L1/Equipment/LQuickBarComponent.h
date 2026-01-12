// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/ControllerComponent.h"
#include "Inventory/LInventoryItemInstance.h"
#include "LQuickBarComponent.generated.h"

class AActor;
class ULEquipmentInstance;
class ULEquipmentManagerComponent;
class UObject;

/**
 * HUD의 QuickBar, MMORPG에서는 Shortcut HUD
 * 
 * 해당 Component는 ControllerComponent를 상속, PlayerController에 붙는다
 * - HUD와 Inventory/Equipment의 다리 역할을 하는 컴포넌트
 */
UCLASS(Blueprintable, meta = (BlueprintSpawnableComponent))
class L1_API ULQuickBarComponent : public UControllerComponent
{
	GENERATED_BODY()
public:
	ULQuickBarComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category = "L")
	void SetActiveSlotIndex(int32 NewIndex);

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	void AddItemToSlot(int32 SlotIndex, ULInventoryItemInstance* Item);

private:
	void UnequipItemInSlot();
	void EquipItemInSlot();

	ULEquipmentManagerComponent* FindEquipmentManager() const;

protected:
	/** HUD QuickBar Slot 개수 */
	UPROPERTY()
	int32 NumSlots = 3;

private:
	/** HUD QuickBar Slot 리스트 */
	UPROPERTY()
	TArray<TObjectPtr<ULInventoryItemInstance>> Slots;

	/** 현재 활성화된 Slot Index */
	UPROPERTY()
	int32 ActiveSlotIndex = -1;

	/** 현재 장착된 장비 정보 */
	UPROPERTY()
	TObjectPtr<ULEquipmentInstance> EquippedItem;
};
