// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/LInventoryManagerComponent.h"
#include "LInventoryItemDefinition.h"
#include "LInventoryItemInstance.h"


ULInventoryItemInstance* FLInventoryList::AddEntry(TSubclassOf<ULInventoryItemDefinition> ItemDef, int32 StackCount)
{
	ULInventoryItemInstance* Result = nullptr;

	check(ItemDef != nullptr);
	check(OwnerComponent);

	AActor* OwningActor = OwnerComponent->GetOwner();
	check(OwningActor->HasAuthority());


	FLInventoryEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.Instance = NewObject<ULInventoryItemInstance>(OwnerComponent->GetOwner());  //@TODO: Using the actor instead of component as the outer due to UE-127172
	NewEntry.Instance->SetItemDef(ItemDef);
	for (ULInventoryItemFragment* Fragment : GetDefault<ULInventoryItemDefinition>(ItemDef)->Fragments)
	{
		if (IsValid(Fragment))
		{
			Fragment->OnInstanceCreated(NewEntry.Instance);
		}
	}
	NewEntry.StackCount = StackCount;
	Result = NewEntry.Instance;

	return Result;
}

ULInventoryManagerComponent::ULInventoryManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer), InventoryList(this)
{
	
}

ULInventoryItemInstance* ULInventoryManagerComponent::AddItemDefinition(TSubclassOf<ULInventoryItemDefinition> ItemDef, int32 StackCount)
{
	ULInventoryItemInstance* Result = nullptr;
	if (ItemDef != nullptr)
	{
		Result = InventoryList.AddEntry(ItemDef, StackCount);
	}
	return Result;
}
