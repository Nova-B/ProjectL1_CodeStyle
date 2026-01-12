// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "Item/Fragments/LTItemFragment_Equippable.h"
#include "LTItemDragDropOperation.generated.h"

class ULTItemInstance;
class ULTInventoryManagerComponent;
class ULTEquipmentManagerComponent;

/**
 * ELTDragSource
 * 드래그 소스 타입
 */
UENUM(BlueprintType)
enum class ELTDragSource : uint8
{
	None,
	Inventory,
	Equipment
};

/**
 * ULTItemDragDropOperation
 * 아이템 드래그 앤 드롭 오퍼레이션
 */
UCLASS()
class L1_API ULTItemDragDropOperation : public UDragDropOperation
{
	GENERATED_BODY()

public:
	/** 드래그 소스 타입 */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	ELTDragSource SourceType = ELTDragSource::None;

	/** 인벤토리 슬롯 위치 (소스가 Inventory인 경우) */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	FIntPoint SourceSlotPosition = FIntPoint(-1, -1);

	/** 장비 슬롯 타입 (소스가 Equipment인 경우) */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	ELTEquipmentSlotType SourceEquipSlot = ELTEquipmentSlotType::None;

	/** 드래그 중인 아이템 인스턴스 */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	TObjectPtr<ULTItemInstance> ItemInstance;

	/** 드래그 중인 아이템 개수 */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	int32 ItemCount = 0;

	/** 인벤토리 매니저 참조 */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	TObjectPtr<ULTInventoryManagerComponent> InventoryManager;

	/** 장비 매니저 참조 */
	UPROPERTY(BlueprintReadWrite, Category = "Drag")
	TObjectPtr<ULTEquipmentManagerComponent> EquipmentManager;

public:
	/** 인벤토리 드래그용 초기화 */
	void InitFromInventory(
		ULTItemInstance* InItemInstance,
		int32 InItemCount,
		const FIntPoint& InSlotPosition,
		ULTInventoryManagerComponent* InInventoryManager,
		ULTEquipmentManagerComponent* InEquipmentManager);

	/** 장비 드래그용 초기화 */
	void InitFromEquipment(
		ULTItemInstance* InItemInstance,
		ELTEquipmentSlotType InSlotType,
		ULTInventoryManagerComponent* InInventoryManager,
		ULTEquipmentManagerComponent* InEquipmentManager);
};
