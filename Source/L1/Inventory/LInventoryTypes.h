// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "LInventoryTypes.generated.h"

class ULInventoryItemInstance;
class ULInventoryItemDefinition;

/**
 * 아이템 레어도 등급
 * Item rarity levels
 */
UENUM(BlueprintType)
enum class ELItemRarity : uint8
{
	Common		UMETA(DisplayName = "Common"),		// 일반 - 회색
	Uncommon	UMETA(DisplayName = "Uncommon"),	// 고급 - 녹색
	Rare		UMETA(DisplayName = "Rare"),		// 희귀 - 파란색
	Epic		UMETA(DisplayName = "Epic"),		// 영웅 - 보라색
	Legendary	UMETA(DisplayName = "Legendary"),	// 전설 - 주황색
	Unique		UMETA(DisplayName = "Unique")		// 유일 - 빨간색
};

/**
 * 아이템 카테고리
 * Item categories for classification
 */
UENUM(BlueprintType)
enum class ELItemCategory : uint8
{
	None		UMETA(DisplayName = "None"),		// 없음
	Weapon		UMETA(DisplayName = "Weapon"),		// 무기
	Armor		UMETA(DisplayName = "Armor"),		// 방어구
	Consumable	UMETA(DisplayName = "Consumable"),	// 소비품
	Material	UMETA(DisplayName = "Material"),	// 재료
	Quest		UMETA(DisplayName = "Quest"),		// 퀘스트 아이템
	Ammo		UMETA(DisplayName = "Ammo"),		// 탄약
	Accessory	UMETA(DisplayName = "Accessory"),	// 액세서리
	Tool		UMETA(DisplayName = "Tool")			// 도구
};

/**
 * 그리드 기반 인벤토리를 위한 아이템 슬롯 크기
 * Item slot size for grid-based inventory
 * 예: 검은 1x3, 방패는 2x2 크기를 차지할 수 있음
 */
USTRUCT(BlueprintType)
struct FLItemSlotSize
{
	GENERATED_BODY()

	// 아이템이 차지하는 가로 슬롯 수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = 1, ClampMax = 10))
	int32 Width = 1;

	// 아이템이 차지하는 세로 슬롯 수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = 1, ClampMax = 10))
	int32 Height = 1;

	FLItemSlotSize() {}
	FLItemSlotSize(int32 InWidth, int32 InHeight) : Width(InWidth), Height(InHeight) {}

	// 총 차지하는 슬롯 개수 반환
	int32 GetTotalSlots() const { return Width * Height; }

	// 유효한 크기인지 확인
	bool IsValid() const { return Width > 0 && Height > 0; }

	bool operator==(const FLItemSlotSize& Other) const
	{
		return Width == Other.Width && Height == Other.Height;
	}
};

/**
 * 그리드 인벤토리에서의 위치
 * Position in grid inventory
 */
USTRUCT(BlueprintType)
struct FLInventoryGridPosition
{
	GENERATED_BODY()

	// 그리드에서의 X 좌표 (가로 위치)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 X = -1;

	// 그리드에서의 Y 좌표 (세로 위치)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 Y = -1;

	FLInventoryGridPosition() {}
	FLInventoryGridPosition(int32 InX, int32 InY) : X(InX), Y(InY) {}

	// 유효한 위치인지 확인 (음수가 아님)
	bool IsValid() const { return X >= 0 && Y >= 0; }

	// 위치를 무효화 (아이템이 인벤토리에 없음을 의미)
	void Invalidate() { X = -1; Y = -1; }

	bool operator==(const FLInventoryGridPosition& Other) const
	{
		return X == Other.X && Y == Other.Y;
	}
};

/**
 * 아이템 줍기 설정
 * Item pickup configuration
 */
USTRUCT(BlueprintType)
struct FLItemPickupConfig
{
	GENERATED_BODY()

	// 자동으로 줍기 여부
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	bool bAutoPickup = false;

	// 줍기 반경 (단위: UE 유닛)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float PickupRadius = 150.0f;

	// 상호작용 키 필요 여부 (false면 접촉시 자동 줍기)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	bool bRequiresInteraction = true;

	// 상호작용 시 표시될 텍스트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	FText InteractionPrompt = FText::FromString("Press E to pick up");
};

/**
 * 인벤토리 변경 관련 델리게이트들
 * Delegates for inventory changes
 */
// 아이템 스택 수량 변경시 호출
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FLInventoryChangedDelegate, ULInventoryItemInstance*, Item, int32, NewStackCount);
// 아이템 추가시 호출
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLInventoryItemAddedDelegate, ULInventoryItemInstance*, Item);
// 아이템 제거시 호출
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLInventoryItemRemovedDelegate, ULInventoryItemInstance*, Item);

/**
 * 그리드 시스템용 인벤토리 슬롯 정보
 * Inventory slot information for grid system
 */
USTRUCT(BlueprintType)
struct FLInventorySlot
{
	GENERATED_BODY()

	// 해당 슬롯에 있는 아이템 인스턴스
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<ULInventoryItemInstance> ItemInstance = nullptr;

	// 스택 개수
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 StackCount = 0;

	// 그리드에서의 위치
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	FLInventoryGridPosition GridPosition;

	// 아이템이 차지하는 크기
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	FLItemSlotSize SlotSize;

	// 이 슬롯의 고유 ID
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 SlotID = -1;

	FLInventorySlot() {}

	// 유효한 슬롯인지 확인 (아이템이 있고 개수가 1개 이상)
	bool IsValid() const { return ItemInstance != nullptr && StackCount > 0; }

	// 슬롯 비우기
	void Clear()
	{
		ItemInstance = nullptr;
		StackCount = 0;
		GridPosition.Invalidate();
	}
};

/**
 * 인벤토리 설정
 * Inventory configuration
 */
USTRUCT(BlueprintType)
struct FLInventoryConfig
{
	GENERATED_BODY()

	// 그리드 기반 인벤토리의 가로 크기
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = 1, ClampMax = 20))
	int32 GridWidth = 10;

	// 그리드 기반 인벤토리의 세로 크기
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = 1, ClampMax = 20))
	int32 GridHeight = 6;

	// 최대 무게 제한 (0 = 무제한)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = 0))
	float MaxWeight = 0.0f;

	// 그리드 기반 인벤토리 사용 여부 (false면 리스트 기반)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	bool bUseGridSystem = true;

	// 최대 스택 크기 강제 설정 (0 = 아이템 정의값 사용)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = 0))
	int32 MaxStackSizeOverride = 0;
};