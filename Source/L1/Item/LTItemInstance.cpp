// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTItemInstance.h"
#include "LTItemTemplate.h"
#include "LTItemFragment.h"
#include "Net/UnrealNetwork.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTItemInstance)

ULTItemInstance::ULTItemInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTItemInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, TemplateClass);
	DOREPLIFETIME(ThisClass, ItemRarity);
}

void ULTItemInstance::Init(TSubclassOf<ULTItemTemplate> InTemplateClass, ELTItemRarity InRarity)
{
	TemplateClass = InTemplateClass;
	ItemRarity = InRarity;

	// Fragment들에게 인스턴스 생성 알림
	if (const ULTItemTemplate* Template = GetTemplate())
	{
		for (const TObjectPtr<ULTItemFragment>& Fragment : Template->Fragments)
		{
			if (IsValid(Fragment))
			{
				Fragment->OnInstanceCreated(this);
			}
		}
	}
}

const ULTItemFragment* ULTItemInstance::FindFragmentByClass(TSubclassOf<ULTItemFragment> FragmentClass) const
{
	if (const ULTItemTemplate* Template = GetTemplate())
	{
		return Template->FindFragmentByClass(FragmentClass);
	}
	return nullptr;
}

const ULTItemTemplate* ULTItemInstance::GetTemplate() const
{
	if (TemplateClass)
	{
		return GetDefault<ULTItemTemplate>(TemplateClass);
	}
	return nullptr;
}

FIntPoint ULTItemInstance::GetSlotCount() const
{
	if (const ULTItemTemplate* Template = GetTemplate())
	{
		return Template->SlotCount;
	}
	return FIntPoint(1, 1);
}

int32 ULTItemInstance::GetMaxStackCount() const
{
	if (const ULTItemTemplate* Template = GetTemplate())
	{
		return Template->MaxStackCount;
	}
	return 1;
}
