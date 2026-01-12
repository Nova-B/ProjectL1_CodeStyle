// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "LTItemTemplate.generated.h"

class ULTItemFragment;
class ULTItemInstance;
class UTexture2D;
class UStaticMesh;

/**
 * ULTItemTemplate
 * 아이템의 정적 정의를 담는 템플릿 클래스
 * 아이템의 기본 속성과 프래그먼트들을 정의
 *
 * Blueprintable: 블루프린트에서 상속 가능
 * Const: 런타임에 수정 불가
 * Abstract: 직접 인스턴스화 불가, 블루프린트로 상속해서 사용
 */
UCLASS(Blueprintable, Const, Abstract)
class L1_API ULTItemTemplate : public UObject
{
	GENERATED_BODY()

public:
	ULTItemTemplate(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif

public:
	/**
	 * 특정 클래스의 프래그먼트를 찾아 반환
	 * @param FragmentClass 찾을 프래그먼트 클래스
	 * @return 찾은 프래그먼트 또는 nullptr
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = "false", meta = (DeterminesOutputType = "FragmentClass"))
	const ULTItemFragment* FindFragmentByClass(TSubclassOf<ULTItemFragment> FragmentClass) const;

	/**
	 * 템플릿 버전의 프래그먼트 검색
	 * @tparam FragmentClass 찾을 프래그먼트 클래스 타입
	 * @return 찾은 프래그먼트 또는 nullptr
	 */
	template <typename FragmentClass>
	const FragmentClass* FindFragmentByClass() const
	{
		return Cast<FragmentClass>(FindFragmentByClass(FragmentClass::StaticClass()));
	}

public:
	// 아이템이 차지하는 인벤토리 슬롯 크기 (Width, Height)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FIntPoint SlotCount = FIntPoint(1, 1);

	// 최대 스택 개수 (1 = 스택 불가)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (ClampMin = 1))
	int32 MaxStackCount = 1;

	// 아이템 표시 이름
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	// 아이템 설명
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText Description;

	// 아이템 아이콘 텍스처
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UTexture2D> IconTexture;

	// 월드에 드롭될 때 사용할 메시 (소프트 레퍼런스로 필요시 로드)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TSoftObjectPtr<UStaticMesh> PickupableMesh;

	// 아이템 기능을 정의하는 프래그먼트 배열
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category = "Item")
	TArray<TObjectPtr<ULTItemFragment>> Fragments;
};
