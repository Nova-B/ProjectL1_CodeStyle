// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipment/LQuickBarComponent.h"

#include "Equipment/LEquipmentDefinition.h"
#include "Equipment/LEquipmentInstance.h"
#include "Equipment/LEquipmentManagerComponent.h"
#include "GameFramework/Pawn.h"
#include "Inventory/InventoryFragment_EquippableItem.h"



ULQuickBarComponent::ULQuickBarComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULQuickBarComponent::SetActiveSlotIndex(int32 NewIndex)
{
	if (Slots.IsValidIndex(NewIndex) && (ActiveSlotIndex != NewIndex))
	{
		//Lyra에서 자주 보이는 패턴
		//1. 이전 장비 해제
		//2. 새로운 장비 장착

		UnequipItemInSlot();

		ActiveSlotIndex = NewIndex;

		EquipItemInSlot();
	}
}

void ULQuickBarComponent::BeginPlay()
{
	if (Slots.Num() < NumSlots)
	{
		Slots.AddDefaulted(NumSlots - Slots.Num());
	}

	Super::BeginPlay();
}

void ULQuickBarComponent::AddItemToSlot(int32 SlotIndex, ULInventoryItemInstance* Item)
{
	//BeginPlay에서 이미 초기화 했기 때문에 접근 가능
	if (Slots.IsValidIndex(SlotIndex) && (Item != nullptr))
	{
		if (Slots[SlotIndex] == nullptr)
		{
			Slots[SlotIndex] = Item;
		}
	}
}

void ULQuickBarComponent::UnequipItemInSlot()
{
	if (ULEquipmentManagerComponent* EquipmentManager = FindEquipmentManager())
	{
		if (EquippedItem)
		{
			EquipmentManager->UnequipItem(EquippedItem);
			EquippedItem = nullptr;
		}
	}
}

void ULQuickBarComponent::EquipItemInSlot()
{
	check(Slots.IsValidIndex(ActiveSlotIndex));
	check(EquippedItem == nullptr);

	if (ULInventoryItemInstance* SlotItem = Slots[ActiveSlotIndex])
	{
		//장비 가능한 Fragment가 있는지 확인
		if (const UInventoryFragment_EquippableItem* EquipInfo = SlotItem->FindFragmentByClass<UInventoryFragment_EquippableItem>())
		{
			//장착하려면 EquipmentDefinition이 있어야 하고, 그렇기 때문에 InventoryFragment_EquippableItem이 EquipmentDefinition을 가지고 있다.
			TSubclassOf<ULEquipmentDefinition> EquipDef = EquipInfo->EquipmentDefinition;
			if (EquipDef)
			{
				if (ULEquipmentManagerComponent* EquipmentManager = FindEquipmentManager())
				{
					EquippedItem = EquipmentManager->EquipItem(EquipDef);
					if (EquippedItem)
					{
						EquippedItem->SetInstigator(SlotItem);
					}
				}
			}
		}
	}
}

ULEquipmentManagerComponent* ULQuickBarComponent::FindEquipmentManager() const
{
	if (AController* OwnerController = Cast<AController>(GetOwner()))
	{
		if (APawn* Pawn = OwnerController->GetPawn())
		{
			return Pawn->FindComponentByClass<ULEquipmentManagerComponent>();
		}
	}
	return nullptr;
}
