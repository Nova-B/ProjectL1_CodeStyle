// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item/Fragments/LTItemFragment_Equippable.h"
#include "LTEquipmentSlotWidget.generated.h"

class UImage;
class USizeBox;
class UTextBlock;
class ULTItemInstance;
class ULTEquipmentManagerComponent;
class ULTEquipmentSlotsWidget;

/**
 * ULTEquipmentSlotWidget
 * 개별 장비 슬롯 위젯
 */
UCLASS()
class L1_API ULTEquipmentSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	ULTEquipmentSlotWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

public:
	virtual void NativePreConstruct() override;

	/** Initialize slot */
	void Init(ULTEquipmentSlotsWidget* InSlotsWidget, ELTEquipmentSlotType InSlotType);

	/** Refresh UI with item */
	void RefreshUI(ULTItemInstance* InItemInstance, int32 InItemCount);

	/** Get slot type */
	ELTEquipmentSlotType GetSlotType() const { return SlotType; }

	/** Get equipped item */
	ULTItemInstance* GetItemInstance() const { return ItemInstance; }

protected:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

protected:
	UPROPERTY()
	TObjectPtr<ULTEquipmentSlotsWidget> SlotsWidget;

	UPROPERTY()
	TObjectPtr<ULTItemInstance> ItemInstance;

	UPROPERTY()
	ELTEquipmentSlotType SlotType = ELTEquipmentSlotType::None;

	UPROPERTY()
	int32 ItemCount = 0;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UTexture2D> BaseIconTexture;

protected:
	/** Slot size box */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> SizeBox_Root;

	/** Background image */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;

	/** Slot type icon (empty state) */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_SlotIcon;

	/** Item icon (when equipped) */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_ItemIcon;

	/** Red overlay (incompatible item drag) */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Red;

	/** Green overlay (compatible item drag) */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Green;
};
