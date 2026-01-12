// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTInventorySlotWidget.h"
#include "LTUIData.h"
#include "LTItemDragDropOperation.h"
#include "LTInventorySlotsWidget.h"
#include "Item/Managers/LTInventoryManagerComponent.h"
#include "Item/Managers/LTEquipmentManagerComponent.h"
#include "Components/SizeBox.h"
#include "Components/Image.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTInventorySlotWidget)

ULTInventorySlotWidget::ULTInventorySlotWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTInventorySlotWidget::Init(ULTInventorySlotsWidget* InSlotsWidget, const FIntPoint& InSlotPosition)
{
	SlotsWidget = InSlotsWidget;
	SlotPosition = InSlotPosition;
}

void ULTInventorySlotWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	const FIntPoint& UnitSlotSize = ULTUIData::Get().UnitSlotSize;
	SizeBox_Root->SetWidthOverride(UnitSlotSize.X);
	SizeBox_Root->SetHeightOverride(UnitSlotSize.Y);

	// Hide highlight initially
	if (IsValid(Image_Highlight))
	{
		Image_Highlight->SetVisibility(ESlateVisibility::Collapsed);
	}
}

bool ULTInventorySlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	// Hide highlight
	if (IsValid(Image_Highlight))
	{
		Image_Highlight->SetVisibility(ESlateVisibility::Collapsed);
	}

	ULTItemDragDropOperation* DragOp = Cast<ULTItemDragDropOperation>(InOperation);
	if (!IsValid(DragOp) || !IsValid(DragOp->InventoryManager))
	{
		return false;
	}

	// Inventory internal move
	if (DragOp->SourceType == ELTDragSource::Inventory)
	{
		// Same position, ignore
		if (DragOp->SourceSlotPosition == SlotPosition)
		{
			return true;
		}

		// Try move/merge
		if (DragOp->InventoryManager->MoveOrMergeItem(DragOp->SourceSlotPosition, SlotPosition))
		{
			return true;
		}

		// Try swap
		if (DragOp->InventoryManager->SwapItems(DragOp->SourceSlotPosition, SlotPosition))
		{
			return true;
		}
	}
	// Equipment to inventory drop
	else if (DragOp->SourceType == ELTDragSource::Equipment && IsValid(DragOp->EquipmentManager))
	{
		return DragOp->EquipmentManager->TryUnequipToInventory(DragOp->SourceEquipSlot, DragOp->InventoryManager);
	}

	return false;
}

void ULTInventorySlotWidget::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	ULTItemDragDropOperation* DragOp = Cast<ULTItemDragDropOperation>(InOperation);
	if (IsValid(DragOp) && IsValid(Image_Highlight))
	{
		Image_Highlight->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
}

void ULTInventorySlotWidget::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);

	if (IsValid(Image_Highlight))
	{
		Image_Highlight->SetVisibility(ESlateVisibility::Collapsed);
	}
}
