// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "LTItemInstance.generated.h"

class ULTItemTemplate;
class ULTItemFragment;

/**
 * ELTItemRarity
 * 아이템 레어도 등급
 */
UENUM(BlueprintType)
enum class ELTItemRarity : uint8
{
	Poor		UMETA(DisplayName = "Poor"),		// 조악
	Common		UMETA(DisplayName = "Common"),		// 일반
	Uncommon	UMETA(DisplayName = "Uncommon"),	// 고급
	Rare		UMETA(DisplayName = "Rare"),		// 희귀
	Epic		UMETA(DisplayName = "Epic"),		// 영웅
	Legendary	UMETA(DisplayName = "Legendary")	// 전설
};

/**
 * ULTItemInstance
 * 아이템의 런타임 인스턴스
 * Template을 참조하며 인스턴스별 레어도를 가짐
 */
UCLASS(BlueprintType)
class L1_API ULTItemInstance : public UObject
{
	GENERATED_BODY()

public:
	ULTItemInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~ UObject interface
	virtual bool IsSupportedForNetworking() const override { return true; }
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~ End of UObject interface

public:
	/** 아이템 인스턴스 초기화 */
	void Init(TSubclassOf<ULTItemTemplate> InTemplateClass, ELTItemRarity InRarity);

	/** Template에서 Fragment 검색 */
	UFUNCTION(BlueprintCallable, Category = "Item")
	const ULTItemFragment* FindFragmentByClass(TSubclassOf<ULTItemFragment> FragmentClass) const;

	template <typename T>
	const T* FindFragmentByClass() const
	{
		return Cast<T>(FindFragmentByClass(T::StaticClass()));
	}

public:
	//~ Getters
	UFUNCTION(BlueprintCallable, Category = "Item")
	TSubclassOf<ULTItemTemplate> GetTemplateClass() const { return TemplateClass; }

	UFUNCTION(BlueprintCallable, Category = "Item")
	const ULTItemTemplate* GetTemplate() const;

	UFUNCTION(BlueprintCallable, Category = "Item")
	ELTItemRarity GetItemRarity() const { return ItemRarity; }

	UFUNCTION(BlueprintCallable, Category = "Item")
	FIntPoint GetSlotCount() const;

	UFUNCTION(BlueprintCallable, Category = "Item")
	int32 GetMaxStackCount() const;

private:
	/** 아이템 정의 클래스 참조 */
	UPROPERTY(Replicated)
	TSubclassOf<ULTItemTemplate> TemplateClass;

	/** 인스턴스별 레어도 (같은 아이템도 다른 레어도 가능) */
	UPROPERTY(Replicated)
	ELTItemRarity ItemRarity = ELTItemRarity::Common;
};
