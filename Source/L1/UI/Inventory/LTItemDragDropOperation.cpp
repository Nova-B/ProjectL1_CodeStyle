// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTItemDragDropOperation.h"
#include "Item/LTItemInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTItemDragDropOperation)

void ULTItemDragDropOperation::InitFromInventory(
	ULTItemInstance* InItemInstance,
	int32 InItemCount,
	const FIntPoint& InSlotPosition,
	ULTInventoryManagerComponent* InInventoryManager,
	ULTEquipmentManagerComponent* InEquipmentManager)
{
	SourceType = ELTDragSource::Inventory;
	ItemInstance = InItemInstance;
	ItemCount = InItemCount;
	SourceSlotPosition = InSlotPosition;
	SourceEquipSlot = ELTEquipmentSlotType::None;
	InventoryManager = InInventoryManager;
	EquipmentManager = InEquipmentManager;
}

void ULTItemDragDropOperation::InitFromEquipment(
	ULTItemInstance* InItemInstance,
	ELTEquipmentSlotType InSlotType,
	ULTInventoryManagerComponent* InInventoryManager,
	ULTEquipmentManagerComponent* InEquipmentManager)
{
	SourceType = ELTDragSource::Equipment;
	ItemInstance = InItemInstance;
	ItemCount = 1; // 장비는 항상 1개
	SourceSlotPosition = FIntPoint(-1, -1);
	SourceEquipSlot = InSlotType;
	InventoryManager = InInventoryManager;
	EquipmentManager = InEquipmentManager;
}
