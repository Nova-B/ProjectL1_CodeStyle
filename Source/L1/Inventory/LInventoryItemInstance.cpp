// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/LInventoryItemInstance.h"
#include "LInventoryItemDefinition.h"

ULInventoryItemInstance::ULInventoryItemInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULInventoryItemInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
}

void ULInventoryItemInstance::SetItemDef(TSubclassOf<ULInventoryItemDefinition> InDef)
{
	ItemDef = InDef;
}

void ULInventoryItemInstance::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.AddStack(Tag, StackCount);
}

void ULInventoryItemInstance::RemoveStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.RemoveStack(Tag, StackCount);
}

int32 ULInventoryItemInstance::GetStatTagStackCount(FGameplayTag Tag) const
{
	return StatTags.GetStackCount(Tag);
}

bool ULInventoryItemInstance::HasStatTag(FGameplayTag Tag) const
{
	return StatTags.ContainsTag(Tag);
}

const ULInventoryItemFragment* ULInventoryItemInstance::FindFragmentByClass(TSubclassOf<ULInventoryItemFragment> FragmentClass) const
{
	if ((ItemDef != nullptr) && (FragmentClass != nullptr))
	{
		//CDO를 통해 찾을 수 있는 이유는 모든 멤버 변수가 EditDefaultsOnly로 선언되어 있기 때문
		return GetDefault<ULInventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
	}

	return nullptr;
}