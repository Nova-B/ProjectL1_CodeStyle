// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Item/Fragments/LTItemFragment_Equippable.h"
#include "LTEquipmentSlotsWidget.generated.h"

class UTextBlock;
class ULTItemInstance;
class ULTEquipmentSlotWidget;
class ULTEquipmentManagerComponent;
class ULTInventoryManagerComponent;

/**
 * FEquipmentInitializeMessage
 * Equipment UI initialization message
 */
USTRUCT(BlueprintType)
struct FLTEquipmentInitializeMessage
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<ULTEquipmentManagerComponent> EquipmentManager;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<ULTInventoryManagerComponent> InventoryManager;
};

/**
 * ULTEquipmentSlotsWidget
 * Equipment panel containing all equipment slots
 */
UCLASS()
class L1_API ULTEquipmentSlotsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	ULTEquipmentSlotsWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

public:
	/** Initialize with equipment manager */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	void InitWithEquipmentManager(FGameplayTag Channel, const FLTEquipmentInitializeMessage& Message);

	/** Get equipment manager */
	ULTEquipmentManagerComponent* GetEquipmentManager() const { return EquipmentManager; }

	/** Get inventory manager (for unequip) */
	ULTInventoryManagerComponent* GetInventoryManager() const { return InventoryManager; }

private:
	/** Construct slot widgets */
	void ConstructUI();

	/** Destruct slot widgets */
	void DestructUI();

	/** Called when equipment entry changed */
	UFUNCTION()
	void OnEquipmentEntryChanged(ELTEquipmentSlotType SlotType, ULTItemInstance* ItemInstance, AActor* SpawnedActor);

	FGameplayMessageListenerHandle MessageListenerHandle;

public:
	/** Message channel tag */
	UPROPERTY(EditAnywhere, meta = (Categories = "Message"))
	FGameplayTag MessageChannelTag;

	/** Title text */
	UPROPERTY(EditAnywhere, Category = "Equipment")
	FText TitleText = FText::FromString(TEXT("Equipment"));

protected:
	UPROPERTY()
	TObjectPtr<ULTEquipmentManagerComponent> EquipmentManager;

	UPROPERTY()
	TObjectPtr<ULTInventoryManagerComponent> InventoryManager;

	UPROPERTY()
	TMap<ELTEquipmentSlotType, TObjectPtr<ULTEquipmentSlotWidget>> SlotWidgetMap;

protected:
	//~ Bind Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Title;

	// Armor slots
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_Head;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_Chest;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_Legs;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_Feet;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_Hands;

	// Weapon slots
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_MainWeapon;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<ULTEquipmentSlotWidget> Slot_SubWeapon;

};
