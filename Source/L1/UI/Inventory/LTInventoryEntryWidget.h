// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LTInventoryEntryWidget.generated.h"

class UImage;
class USizeBox;
class UTextBlock;
class ULTItemInstance;
class ULTInventorySlotsWidget;

/**
 * ULTInventoryEntryWidget
 * Inventory item display widget
 */
UCLASS()
class L1_API ULTInventoryEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	ULTInventoryEntryWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

public:
	/** Initialize */
	void Init(ULTInventorySlotsWidget* InSlotsWidget, ULTItemInstance* InItemInstance, int32 InItemCount, const FIntPoint& InSlotPosition);

	/** Refresh UI */
	void RefreshUI(ULTItemInstance* InItemInstance, int32 InItemCount);

	/** Refresh item count only */
	void RefreshItemCount(int32 InItemCount);

	/** Get item instance */
	ULTItemInstance* GetItemInstance() const { return ItemInstance; }

	/** Get slot position */
	FIntPoint GetSlotPosition() const { return SlotPosition; }

protected:
	//~ Drag & Drop
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;

protected:
	UPROPERTY()
	TObjectPtr<ULTInventorySlotsWidget> SlotsWidget;

	UPROPERTY()
	TObjectPtr<ULTItemInstance> ItemInstance;

	UPROPERTY()
	int32 ItemCount = 0;

	UPROPERTY()
	FIntPoint SlotPosition = FIntPoint(-1, -1);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> SizeBox_Root;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Count;
};
