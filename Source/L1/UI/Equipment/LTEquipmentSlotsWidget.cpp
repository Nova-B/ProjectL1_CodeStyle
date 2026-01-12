// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTEquipmentSlotsWidget.h"
#include "LTEquipmentSlotWidget.h"
#include "Item/LTItemInstance.h"
#include "Item/Managers/LTEquipmentManagerComponent.h"
#include "Components/TextBlock.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTEquipmentSlotsWidget)

ULTEquipmentSlotsWidget::ULTEquipmentSlotsWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTEquipmentSlotsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (Text_Title)
	{
		Text_Title->SetText(TitleText);
	}

	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	MessageListenerHandle = MessageSubsystem.RegisterListener<FLTEquipmentInitializeMessage>(
		MessageChannelTag,
		this,
		&ThisClass::InitWithEquipmentManager);
}

void ULTEquipmentSlotsWidget::NativeDestruct()
{
	DestructUI();
	Super::NativeDestruct();
}

void ULTEquipmentSlotsWidget::InitWithEquipmentManager(FGameplayTag Channel, const FLTEquipmentInitializeMessage& Message)
{
	if (!IsValid(Message.EquipmentManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTEquipmentSlotsWidget] Invalid EquipmentManager"));
		return;
	}

	DestructUI();

	EquipmentManager = Message.EquipmentManager;
	InventoryManager = Message.InventoryManager;

	ConstructUI();
}

void ULTEquipmentSlotsWidget::ConstructUI()
{
	if (!IsValid(EquipmentManager))
	{
		return;
	}

	// Build slot widget map
	SlotWidgetMap.Empty();
	SlotWidgetMap.Add(ELTEquipmentSlotType::Head, Slot_Head);
	SlotWidgetMap.Add(ELTEquipmentSlotType::Chest, Slot_Chest);
	SlotWidgetMap.Add(ELTEquipmentSlotType::Legs, Slot_Legs);
	SlotWidgetMap.Add(ELTEquipmentSlotType::Feet, Slot_Feet);
	SlotWidgetMap.Add(ELTEquipmentSlotType::Hands, Slot_Hands);
	SlotWidgetMap.Add(ELTEquipmentSlotType::MainWeapon, Slot_MainWeapon);
	SlotWidgetMap.Add(ELTEquipmentSlotType::SubWeapon, Slot_SubWeapon);

	// Initialize each slot
	for (auto& Pair : SlotWidgetMap)
	{
		if (ULTEquipmentSlotWidget* SlotWidget = Pair.Value)
		{
			SlotWidget->Init(this, Pair.Key);

			// Display current equipped item
			ULTItemInstance* ItemInstance = EquipmentManager->GetEquippedItem(Pair.Key);
			if (IsValid(ItemInstance))
			{
				SlotWidget->RefreshUI(ItemInstance, 1);
			}
		}
	}

	// Bind delegate
	EquipmentManager->OnEquipmentChanged.AddDynamic(this, &ThisClass::OnEquipmentEntryChanged);
}

void ULTEquipmentSlotsWidget::DestructUI()
{
	if (IsValid(EquipmentManager))
	{
		EquipmentManager->OnEquipmentChanged.RemoveDynamic(this, &ThisClass::OnEquipmentEntryChanged);
	}

	SlotWidgetMap.Empty();
	EquipmentManager = nullptr;
	InventoryManager = nullptr;
}

void ULTEquipmentSlotsWidget::OnEquipmentEntryChanged(ELTEquipmentSlotType SlotType, ULTItemInstance* ItemInstance, AActor* SpawnedActor)
{
	if (TObjectPtr<ULTEquipmentSlotWidget>* FoundPtr = SlotWidgetMap.Find(SlotType))
	{
		if (ULTEquipmentSlotWidget* SlotWidget = FoundPtr->Get())
		{
			// Equipment items typically have stack count of 1
			SlotWidget->RefreshUI(ItemInstance, IsValid(ItemInstance) ? 1 : 0);
		}
	}
	else
	{

		UE_LOG(LogTemp, Warning, TEXT("[LTEquipmentSlotsWidget] No widget found for slot type: %s"), *UEnum::GetValueAsString(SlotType));
	}
}
