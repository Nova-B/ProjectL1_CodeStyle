// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Blueprint/UserWidget.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameplayTagContainer.h"
#include "LTInventorySlotsWidget.generated.h"

class UOverlay;
class UTextBlock;
class UCanvasPanel;
class UUniformGridPanel;
class ULTItemInstance;
class ULTInventorySlotWidget;
class ULTInventoryEntryWidget;
class ULTInventoryManagerComponent;

USTRUCT(BlueprintType)
struct FInventoryInitializeMessage
{
	GENERATED_BODY()
public:

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<ULTInventoryManagerComponent> InventoryManager;
};

/**
 * ULTInventorySlotsWidget
 * Inventory grid container widget
 */
UCLASS()
class L1_API ULTInventorySlotsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	ULTInventorySlotsWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

public:
	/** Set inventory manager and initialize UI */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void InitWithInventoryManager(FGameplayTag Channel, const FInventoryInitializeMessage& Message);

	/** Get inventory manager */
	ULTInventoryManagerComponent* GetInventoryManager() const { return InventoryManager; }

protected:
	//~ Drag & Drop
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

private:
	/** Construct UI */
	void ConstructUI();

	/** Destruct UI */
	void DestructUI();

	/** Called when inventory entry changed */
	UFUNCTION()
	void OnInventoryEntryChanged(ULTItemInstance* ItemInstance, int32 ItemCount, FIntPoint SlotPosition);

	FGameplayMessageListenerHandle MessageListenerHandle;

	UPROPERTY(EditAnywhere, meta = (Categories = "Message"))
	FGameplayTag MessageChannelTag;

public:
	/** Title text */
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FText TitleText = FText::FromString(TEXT("Inventory"));

protected:
	UPROPERTY()
	TArray<TObjectPtr<ULTInventorySlotWidget>> SlotWidgets;

	UPROPERTY()
	TArray<TObjectPtr<ULTInventoryEntryWidget>> EntryWidgets;

	UPROPERTY()
	TObjectPtr<ULTInventoryManagerComponent> InventoryManager;

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Title;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UOverlay> Overlay_Slots;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> GridPanel_Slots;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> CanvasPanel_Entries;
};
