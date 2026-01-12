// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LTInventorySlotWidget.generated.h"

class USizeBox;
class UImage;
class ULTInventorySlotsWidget;

/**
 * ULTInventorySlotWidget
 * Inventory empty slot widget (background)
 */
UCLASS()
class L1_API ULTInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	ULTInventorySlotWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

public:
	/** Initialize with parent and position */
	void Init(ULTInventorySlotsWidget* InSlotsWidget, const FIntPoint& InSlotPosition);

	/** Get slot position */
	FIntPoint GetSlotPosition() const { return SlotPosition; }

protected:
	virtual void NativeOnInitialized() override;

	//~ Drag & Drop
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

protected:
	UPROPERTY()
	TObjectPtr<ULTInventorySlotsWidget> SlotsWidget;

	UPROPERTY()
	FIntPoint SlotPosition = FIntPoint(-1, -1);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> SizeBox_Root;

	UPROPERTY(meta = (BindWidget, OptionalWidget = true))
	TObjectPtr<UImage> Image_Highlight;
};
