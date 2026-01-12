// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTUIData.h"
#include "System/LAssetManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTUIData)

const ULTUIData& ULTUIData::Get()
{
	const ULTUIData* UIData = ULAssetManager::Get().GetUIData();
	check(UIData);
	return *UIData;
}

FColor ULTUIData::GetRarityColor(ELTItemRarity ItemRarity) const
{
	const int32 Index = static_cast<int32>(ItemRarity);
	if (Index < 0 || Index > static_cast<int32>(ELTItemRarity::Legendary))
	{
		return FColor::White;
	}
	return RarityInfos[Index].Color;
}

UTexture2D* ULTUIData::GetRarityTexture(ELTItemRarity ItemRarity) const
{
	const int32 Index = static_cast<int32>(ItemRarity);
	if (Index < 0 || Index > static_cast<int32>(ELTItemRarity::Legendary))
	{
		return nullptr;
	}
	return RarityInfos[Index].EntryTexture;
}
