// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTItemTemplate.h"
#include "LTItemFragment.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTItemTemplate)

ULTItemTemplate::ULTItemTemplate(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

#if WITH_EDITOR
EDataValidationResult ULTItemTemplate::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	// SlotCount 유효성 검사
	if (SlotCount.X < 1 || SlotCount.Y < 1)
	{
		Context.AddError(FText::FromString(TEXT("SlotCount must be at least 1x1")));
		Result = EDataValidationResult::Invalid;
	}

	// MaxStackCount 유효성 검사
	if (MaxStackCount < 1)
	{
		Context.AddError(FText::FromString(TEXT("MaxStackCount must be at least 1")));
		Result = EDataValidationResult::Invalid;
	}

	// 프래그먼트 유효성 검사
	for (const TObjectPtr<ULTItemFragment>& Fragment : Fragments)
	{
		if (!IsValid(Fragment))
		{
			Context.AddError(FText::FromString(TEXT("Null fragment found in Fragments array")));
			Result = EDataValidationResult::Invalid;
		}
	}

	return Result;
}
#endif

const ULTItemFragment* ULTItemTemplate::FindFragmentByClass(TSubclassOf<ULTItemFragment> FragmentClass) const
{
	if (FragmentClass)
	{
		for (const TObjectPtr<ULTItemFragment>& Fragment : Fragments)
		{
			if (IsValid(Fragment) && Fragment->IsA(FragmentClass))
			{
				return Fragment;
			}
		}
	}
	return nullptr;
}
