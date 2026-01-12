// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTEquipmentSlotWidget.h"
#include "LTEquipmentSlotsWidget.h"
#include "UI/Inventory/LTUIData.h"
#include "UI/Inventory/LTItemDragDropOperation.h"
#include "Item/LTItemInstance.h"
#include "Item/LTItemTemplate.h"
#include "Item/Managers/LTEquipmentManagerComponent.h"
#include "Item/Managers/LTInventoryManagerComponent.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTEquipmentSlotWidget)

namespace
{
	FText GetSlotLabel(ELTEquipmentSlotType SlotType)
	{
		switch (SlotType)
		{
		case ELTEquipmentSlotType::Head:       return FText::FromString(TEXT("Head"));
		case ELTEquipmentSlotType::Chest:      return FText::FromString(TEXT("Chest"));
		case ELTEquipmentSlotType::Legs:       return FText::FromString(TEXT("Legs"));
		case ELTEquipmentSlotType::Feet:       return FText::FromString(TEXT("Feet"));
		case ELTEquipmentSlotType::Hands:      return FText::FromString(TEXT("Hands"));
		case ELTEquipmentSlotType::MainWeapon: return FText::FromString(TEXT("Main"));
		case ELTEquipmentSlotType::SubWeapon:  return FText::FromString(TEXT("Sub"));
		default: return FText::GetEmpty();
		}
	}
}

ULTEquipmentSlotWidget::ULTEquipmentSlotWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTEquipmentSlotWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	// Set base icon for empty state
	if (Image_SlotIcon)
	{
		if (BaseIconTexture)
		{
			Image_SlotIcon->SetBrushFromTexture(BaseIconTexture);
		}
		else
		{
			Image_SlotIcon->SetVisibility(ESlateVisibility::Hidden);
			Image_SlotIcon->SetColorAndOpacity(FLinearColor(1, 1, 1, 0));
		}
	}

	// Hide highlight images initially
	if (Image_Red)
	{
		Image_Red->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (Image_Green)
	{
		Image_Green->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void ULTEquipmentSlotWidget::Init(ULTEquipmentSlotsWidget* InSlotsWidget, ELTEquipmentSlotType InSlotType)
{
	SlotsWidget = InSlotsWidget;
	SlotType = InSlotType;

	// Initially empty
	RefreshUI(nullptr, 0);
}

void ULTEquipmentSlotWidget::RefreshUI(ULTItemInstance* InItemInstance, int32 InItemCount)
{
	ItemInstance = InItemInstance;
	ItemCount = InItemCount;

	const bool bHasItem = (IsValid(ItemInstance) && ItemCount > 0);

	// Show/hide slot icon vs item icon
	if (Image_SlotIcon)
	{
		Image_SlotIcon->SetVisibility(bHasItem ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
	}

	if (Image_ItemIcon)
	{
		Image_ItemIcon->SetVisibility(bHasItem ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);

		if (bHasItem)
		{
			const ULTItemTemplate* Template = ItemInstance->GetTemplate();
			if (IsValid(Template) && IsValid(Template->IconTexture))
			{
				Image_ItemIcon->SetBrushFromTexture(Template->IconTexture);
			}
		}
	}

	// Update background based on rarity
	if (Image_Background)
	{
		if (bHasItem)
		{
			UTexture2D* RarityTexture = ULTUIData::Get().GetRarityTexture(ItemInstance->GetItemRarity());
			if (RarityTexture)
			{
				Image_Background->SetBrushFromTexture(RarityTexture);
			}
		}
	}
}

FReply ULTEquipmentSlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && IsValid(ItemInstance))
	{
		return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply ULTEquipmentSlotWidget::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && IsValid(ItemInstance))
	{
		// Double click to unequip to inventory
		if (IsValid(SlotsWidget))
		{
			ULTEquipmentManagerComponent* EquipmentManager = SlotsWidget->GetEquipmentManager();
			ULTInventoryManagerComponent* InventoryManager = SlotsWidget->GetInventoryManager();

			if (IsValid(EquipmentManager) && IsValid(InventoryManager))
			{
				EquipmentManager->TryUnequipToInventory(SlotType, InventoryManager);
			}
		}
		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDoubleClick(InGeometry, InMouseEvent);
}

void ULTEquipmentSlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	if (!IsValid(ItemInstance) || !IsValid(SlotsWidget))
	{
		return;
	}

	ULTEquipmentManagerComponent* EquipManager = SlotsWidget->GetEquipmentManager();
	ULTInventoryManagerComponent* InvManager = SlotsWidget->GetInventoryManager();

	if (!IsValid(EquipManager))
	{
		return;
	}

	// DragDropOperation 생성
	ULTItemDragDropOperation* DragOp = NewObject<ULTItemDragDropOperation>();
	DragOp->InitFromEquipment(ItemInstance, SlotType, InvManager, EquipManager);

	// 드래그 비주얼 설정
	DragOp->DefaultDragVisual = this;
	DragOp->Pivot = EDragPivot::CenterCenter;

	OutOperation = DragOp;
}

bool ULTEquipmentSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	UE_LOG(LogTemp, Log, TEXT("[EquipmentSlot] NativeOnDrop called"));

	// 하이라이트 해제
	if (Image_Red)
	{
		Image_Red->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (Image_Green)
	{
		Image_Green->SetVisibility(ESlateVisibility::Collapsed);
	}

	ULTItemDragDropOperation* DragOp = Cast<ULTItemDragDropOperation>(InOperation);
	if (!DragOp || !IsValid(SlotsWidget))
	{
		UE_LOG(LogTemp, Warning, TEXT("[EquipmentSlot] NativeOnDrop: Invalid DragOp or SlotsWidget"));
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("[EquipmentSlot] DragOp SourceType: %d, Item: %s"),
		static_cast<int32>(DragOp->SourceType),
		DragOp->ItemInstance ? *DragOp->ItemInstance->GetTemplate()->DisplayName.ToString() : TEXT("None"));

	ULTEquipmentManagerComponent* EquipManager = SlotsWidget->GetEquipmentManager();
	ULTInventoryManagerComponent* InvManager = SlotsWidget->GetInventoryManager();

	if (!IsValid(EquipManager) || !IsValid(InvManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("[EquipmentSlot] NativeOnDrop: EquipManager=%s, InvManager=%s"),
			IsValid(EquipManager) ? TEXT("Valid") : TEXT("Null"),
			IsValid(InvManager) ? TEXT("Valid") : TEXT("Null"));
		return false;
	}

	// 인벤토리에서 장비 슬롯으로 드롭
	if (DragOp->SourceType == ELTDragSource::Inventory)
	{
		UE_LOG(LogTemp, Log, TEXT("[EquipmentSlot] Trying TryEquipFromInventory at (%d, %d)"),
			DragOp->SourceSlotPosition.X, DragOp->SourceSlotPosition.Y);
		bool bResult = EquipManager->TryEquipFromInventory(InvManager, DragOp->SourceSlotPosition);
		UE_LOG(LogTemp, Log, TEXT("[EquipmentSlot] TryEquipFromInventory result: %s"), bResult ? TEXT("Success") : TEXT("Failed"));
		return bResult;
	}
	// 장비 슬롯 간 교환 (현재 지원하지 않음)
	else if (DragOp->SourceType == ELTDragSource::Equipment)
	{
		// 같은 슬롯이면 무시
		if (DragOp->SourceEquipSlot == SlotType)
		{
			return true;
		}
		// 다른 타입의 슬롯은 교환 불가
		return false;
	}

	return false;
}

void ULTEquipmentSlotWidget::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	ULTItemDragDropOperation* DragOp = Cast<ULTItemDragDropOperation>(InOperation);
	if (!DragOp || !IsValid(DragOp->ItemInstance))
	{
		return;
	}

	// 인벤토리에서 드래그한 경우만 호환성 체크
	if (DragOp->SourceType == ELTDragSource::Inventory)
	{
		// Equippable Fragment 확인
		const ULTItemFragment_Equippable* Fragment = DragOp->ItemInstance->FindFragmentByClass<ULTItemFragment_Equippable>();

		bool bCompatible = false;
		if (Fragment && Fragment->SlotType == SlotType)
		{
			bCompatible = true;
		}

		// 호환성에 따라 표시
		if (Image_Green)
		{
			Image_Green->SetVisibility(bCompatible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
		}
		if (Image_Red)
		{
			Image_Red->SetVisibility(bCompatible ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
		}
	}
}

void ULTEquipmentSlotWidget::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);

	// 하이라이트 해제
	if (Image_Red)
	{
		Image_Red->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (Image_Green)
	{
		Image_Green->SetVisibility(ESlateVisibility::Collapsed);
	}
}
