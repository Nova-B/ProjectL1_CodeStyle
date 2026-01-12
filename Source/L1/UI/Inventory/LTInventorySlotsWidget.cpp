// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTInventorySlotsWidget.h"
#include "LTUIData.h"
#include "LTInventorySlotWidget.h"
#include "LTInventoryEntryWidget.h"
#include "LTItemDragDropOperation.h"
#include "Item/LTItemInstance.h"
#include "Item/LTItemTemplate.h"
#include "Item/Managers/LTInventoryManagerComponent.h"
#include "Item/Managers/LTEquipmentManagerComponent.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/UniformGridPanel.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTInventorySlotsWidget)

ULTInventorySlotsWidget::ULTInventorySlotsWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTInventorySlotsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Text_Title->SetText(TitleText);
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	MessageListenerHandle = MessageSubsystem.RegisterListener<FInventoryInitializeMessage>(
		MessageChannelTag,
		this,
		&ThisClass::InitWithInventoryManager);
}

void ULTInventorySlotsWidget::NativeDestruct()
{
	DestructUI();
	Super::NativeDestruct();
}

void ULTInventorySlotsWidget::InitWithInventoryManager(FGameplayTag Channel, const FInventoryInitializeMessage& Message)
{
	if (!IsValid(Message.InventoryManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventorySlotsWidget] Invalid InventoryManager"));
		return;
	}

	// Clear existing UI
	DestructUI();

	InventoryManager = Message.InventoryManager;
	ConstructUI();
}

void ULTInventorySlotsWidget::ConstructUI()
{
	if (!IsValid(InventoryManager))
	{
		return;
	}

	const FIntPoint& GridSize = InventoryManager->GetGridSize();
	const int32 TotalSlots = GridSize.X * GridSize.Y;

	SlotWidgets.SetNum(TotalSlots);
	EntryWidgets.SetNum(TotalSlots);

	// Create empty slot widgets
	TSubclassOf<ULTInventorySlotWidget> SlotWidgetClass = ULTUIData::Get().InventorySlotWidgetClass;
	if (SlotWidgetClass)
	{
		for (int32 Y = 0; Y < GridSize.Y; ++Y)
		{
			for (int32 X = 0; X < GridSize.X; ++X)
			{
				ULTInventorySlotWidget* SlotWidget = CreateWidget<ULTInventorySlotWidget>(GetOwningPlayer(), SlotWidgetClass);
				SlotWidget->Init(this, FIntPoint(X, Y));
				const int32 Index = Y * GridSize.X + X;
				SlotWidgets[Index] = SlotWidget;
				GridPanel_Slots->AddChildToUniformGrid(SlotWidget, Y, X);
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventorySlotsWidget] InventorySlotWidgetClass is not set in UIData"));
	}

	// Display existing items
	const TArray<FLTInventoryEntry>& Entries = InventoryManager->GetAllEntries();
	for (const FLTInventoryEntry& Entry : Entries)
	{
		if (ULTItemInstance* ItemInstance = Entry.GetItemInstance())
		{
			OnInventoryEntryChanged(ItemInstance, Entry.GetStackCount(), Entry.GetSlotPosition());
		}
	}

	// Bind delegate
	InventoryManager->OnInventoryChanged.AddDynamic(this, &ThisClass::OnInventoryEntryChanged);
}

void ULTInventorySlotsWidget::DestructUI()
{
	if (IsValid(InventoryManager))
	{
		InventoryManager->OnInventoryChanged.RemoveDynamic(this, &ThisClass::OnInventoryEntryChanged);
	}

	CanvasPanel_Entries->ClearChildren();
	EntryWidgets.Reset();

	GridPanel_Slots->ClearChildren();
	SlotWidgets.Reset();

	InventoryManager = nullptr;
}

void ULTInventorySlotsWidget::OnInventoryEntryChanged(ULTItemInstance* ItemInstance, int32 ItemCount, FIntPoint SlotPosition)
{
	if (!IsValid(InventoryManager))
	{
		return;
	}

	const FIntPoint& GridSize = InventoryManager->GetGridSize();
	const int32 SlotIndex = SlotPosition.Y * GridSize.X + SlotPosition.X;

	if (!EntryWidgets.IsValidIndex(SlotIndex))
	{
		return;
	}

	// If existing widget has the same item, just update count
	if (ULTInventoryEntryWidget* ExistingWidget = EntryWidgets[SlotIndex])
	{
		if (ExistingWidget->GetItemInstance() == ItemInstance && IsValid(ItemInstance))
		{
			ExistingWidget->RefreshItemCount(ItemCount);
			return;
		}

		// Remove existing widget if different item
		CanvasPanel_Entries->RemoveChild(ExistingWidget);
		EntryWidgets[SlotIndex] = nullptr;
	}

	// Create new widget if item exists
	if (IsValid(ItemInstance) && ItemCount > 0)
	{
		TSubclassOf<ULTInventoryEntryWidget> EntryWidgetClass = ULTUIData::Get().InventoryEntryWidgetClass;
		if (!EntryWidgetClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("[LTInventorySlotsWidget] InventoryEntryWidgetClass is not set in UIData"));
			return;
		}

		ULTInventoryEntryWidget* EntryWidget = CreateWidget<ULTInventoryEntryWidget>(GetOwningPlayer(), EntryWidgetClass);
		EntryWidgets[SlotIndex] = EntryWidget;

		EntryWidget->Init(this, ItemInstance, ItemCount, SlotPosition);

		// Add to canvas and set position
		UCanvasPanelSlot* CanvasSlot = CanvasPanel_Entries->AddChildToCanvas(EntryWidget);
		CanvasSlot->SetAutoSize(true);

		const FIntPoint& UnitSlotSize = ULTUIData::Get().UnitSlotSize;
		CanvasSlot->SetPosition(FVector2D(SlotPosition.X * UnitSlotSize.X, SlotPosition.Y * UnitSlotSize.Y));
	}
}

bool ULTInventorySlotsWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	ULTItemDragDropOperation* DragOp = Cast<ULTItemDragDropOperation>(InOperation);
	if (!IsValid(DragOp) || !IsValid(InventoryManager))
	{
		return false;
	}

	// Equipment to inventory drop
	if (DragOp->SourceType == ELTDragSource::Equipment && IsValid(DragOp->EquipmentManager))
	{
		return DragOp->EquipmentManager->TryUnequipToInventory(DragOp->SourceEquipSlot, InventoryManager);
	}

	return false;
}
