// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "LInventoryTypes.h"
#include "LInventoryItemDefinition.generated.h"

class ULInventoryItemInstance;


//////////////////////////////////////////////////////////////////////

// Represents a fragment of an item definition
// Item에 핵심적인 내용 - Component와 비슷한 역할을 한다
// Item Actor의 클래스를 계속 상속하다보면 상속 개수도 많아지고, 복잡해진다.
// 장착 가능한 아이템, 소비 가능한 아이템으로 class actor를 만들었는데
// 만약 장착 가능하며 소비 가능한 아이템이 있다면? 이런 경우를 위해 Fragment를 사용한다.
UCLASS(DefaultToInstanced, EditInlineNew, Abstract)
class L1_API ULInventoryItemFragment : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnInstanceCreated(ULInventoryItemInstance* Instance) const {}
};

//////////////////////////////////////////////////////////////////////
/**
 * 
 */
//Definition과 instance를 나누는 이유는 뭘까?
//instance를 통해 Fragment를 가져올 수 있다.
UCLASS(Blueprintable, Const, Abstract)
class L1_API ULInventoryItemDefinition : public UObject
{
	GENERATED_BODY()
public:
	ULInventoryItemDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Display)
	FText DisplayName;

	//UPROPERTY Instanced, EditInlineNew, Abstract가 추가된 이유
	//결국 프래그먼트를 에디터 상에서 추가하는 것이기 때문에 저장이 안되서 instanced 추가
	//CDO에 적용되지 않아서 EditInlineNew, Abstract 추가
	//이런 방식으로 안하게 되면 프래그먼트 추가할 때마다 Fragment BP를 만들어서 부착하는 방식을 사용해야 한다
	/** 아이템 능력에 대한 컴포넌트 추가 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Display, Instanced)
	TArray<TObjectPtr<ULInventoryItemFragment>> Fragments;

	// Extended Properties (Essential only)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Extended")
	ELItemCategory ItemCategory = ELItemCategory::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Extended")
	ELItemRarity ItemRarity = ELItemRarity::Common;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Extended")
	FLItemSlotSize SlotSize = FLItemSlotSize(1, 1);

public:
	const ULInventoryItemFragment* FindFragmentByClass(TSubclassOf<ULInventoryItemFragment> FragmentClass) const;

	// Helper functions
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item")
	bool IsStackable() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item")
	FLinearColor GetRarityColor() const;
};
