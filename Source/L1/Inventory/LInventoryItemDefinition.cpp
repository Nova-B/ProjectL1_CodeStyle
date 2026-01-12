// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/LInventoryItemDefinition.h"

ULInventoryItemDefinition::ULInventoryItemDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{

}

const ULInventoryItemFragment* ULInventoryItemDefinition::FindFragmentByClass(TSubclassOf<ULInventoryItemFragment> FragmentClass) const
{
	if (FragmentClass != nullptr)
	{
		for (ULInventoryItemFragment* Fragment : Fragments)
		{
			if (IsValid(Fragment) && Fragment->IsA(FragmentClass))
			{
				return Fragment;
			}
		}
	}

	return nullptr;
}

bool ULInventoryItemDefinition::IsStackable() const
{
	// 기본 스택 가능 여부 확인 - Fragment 시스템으로 확장 가능
	// 1x1 크기 아이템만 스택 가능하다고 가정 (큰 아이템은 스택 불가)
	return SlotSize.Width == 1 && SlotSize.Height == 1;
}

FLinearColor ULInventoryItemDefinition::GetRarityColor() const
{
	// 레어도에 따른 색상 반환 - UI에서 아이템 테두리나 배경색으로 사용
	switch (ItemRarity)
	{
	case ELItemRarity::Common:
		return FLinearColor(0.5f, 0.5f, 0.5f); // 회색 - 일반 아이템
	case ELItemRarity::Uncommon:
		return FLinearColor(0.0f, 1.0f, 0.0f); // 녹색 - 고급 아이템
	case ELItemRarity::Rare:
		return FLinearColor(0.0f, 0.5f, 1.0f); // 파란색 - 희귀 아이템
	case ELItemRarity::Epic:
		return FLinearColor(0.5f, 0.0f, 1.0f); // 보라색 - 영웅 아이템
	case ELItemRarity::Legendary:
		return FLinearColor(1.0f, 0.5f, 0.0f); // 주황색 - 전설 아이템
	case ELItemRarity::Unique:
		return FLinearColor(1.0f, 0.0f, 0.0f); // 빨간색 - 유일 아이템
	default:
		return FLinearColor::White; // 기본 흰색
	}
}
