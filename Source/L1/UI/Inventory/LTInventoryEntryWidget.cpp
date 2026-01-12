// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTInventoryEntryWidget.h"
#include "LTUIData.h"
#include "LTItemDragDropOperation.h"
#include "LTInventorySlotsWidget.h"
#include "Item/LTItemInstance.h"
#include "Item/LTItemTemplate.h"
#include "Item/Managers/LTInventoryManagerComponent.h"
#include "Item/Managers/LTEquipmentManagerComponent.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTInventoryEntryWidget)

ULTInventoryEntryWidget::ULTInventoryEntryWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTInventoryEntryWidget::Init(ULTInventorySlotsWidget* InSlotsWidget, ULTItemInstance* InItemInstance, int32 InItemCount, const FIntPoint& InSlotPosition)
{
	SlotsWidget = InSlotsWidget;
	SlotPosition = InSlotPosition;
	RefreshUI(InItemInstance, InItemCount);
}

void ULTInventoryEntryWidget::RefreshUI(ULTItemInstance* InItemInstance, int32 InItemCount)
{
	ItemInstance = InItemInstance;
	ItemCount = InItemCount;

	if (!IsValid(ItemInstance))
	{
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	SetVisibility(ESlateVisibility::Visible);

	const ULTItemTemplate* Template = ItemInstance->GetTemplate();
	if (!IsValid(Template))
	{
		return;
	}

	// Set size (unit slot size * item slot count)
	const FIntPoint& UnitSlotSize = ULTUIData::Get().UnitSlotSize;
	const FIntPoint& SlotCount = Template->SlotCount;
	SizeBox_Root->SetWidthOverride(UnitSlotSize.X * SlotCount.X);
	SizeBox_Root->SetHeightOverride(UnitSlotSize.Y * SlotCount.Y);

	// Set icon
	if (IsValid(Template->IconTexture))
	{
		Image_Icon->SetBrushFromTexture(Template->IconTexture);
	}

	// Set background color by rarity
	const FColor RarityColor = ULTUIData::Get().GetRarityColor(ItemInstance->GetItemRarity());
	Image_Background->SetColorAndOpacity(FLinearColor(RarityColor));

	// Update item count display
	RefreshItemCount(InItemCount);
}

void ULTInventoryEntryWidget::RefreshItemCount(int32 InItemCount)
{
	ItemCount = InItemCount;

	if (ItemCount <= 1)
	{
		Text_Count->SetText(FText::GetEmpty());
	}
	else
	{
		Text_Count->SetText(FText::AsNumber(ItemCount));
	}
}

FReply ULTInventoryEntryWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && IsValid(ItemInstance))
	{
		return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void ULTInventoryEntryWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	UE_LOG(LogTemp, Log, TEXT("[InventoryEntry] NativeOnDragDetected called"));

	if (!IsValid(ItemInstance) || !IsValid(SlotsWidget))
	{
		UE_LOG(LogTemp, Warning, TEXT("[InventoryEntry] ItemInstance or SlotsWidget is null"));
		return;
	}

	ULTInventoryManagerComponent* InvManager = SlotsWidget->GetInventoryManager();
	if (!IsValid(InvManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("[InventoryEntry] InventoryManager is null"));
		return;
	}

	// EquipmentManager를 Owner에서 찾기
	ULTEquipmentManagerComponent* EquipManager = nullptr;
	if (AActor* OwnerActor = InvManager->GetOwner())
	{
		EquipManager = OwnerActor->FindComponentByClass<ULTEquipmentManagerComponent>();
	}

	UE_LOG(LogTemp, Log, TEXT("[InventoryEntry] Creating DragOp: Item=%s, SlotPos=(%d,%d), EquipManager=%s"),
		*ItemInstance->GetTemplate()->DisplayName.ToString(),
		SlotPosition.X, SlotPosition.Y,
		IsValid(EquipManager) ? TEXT("Valid") : TEXT("Null"));

	// DragDropOperation 생성
	ULTItemDragDropOperation* DragOp = NewObject<ULTItemDragDropOperation>();
	DragOp->InitFromInventory(ItemInstance, ItemCount, SlotPosition, InvManager, EquipManager);

	// 드래그 비주얼 설정 (자신을 복제)
	DragOp->DefaultDragVisual = this;
	DragOp->Pivot = EDragPivot::CenterCenter;

	OutOperation = DragOp;

	UE_LOG(LogTemp, Log, TEXT("[InventoryEntry] DragOp created successfully"));
}
