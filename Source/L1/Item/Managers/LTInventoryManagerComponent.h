// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Item/LTItemInstance.h"
#include "LTInventoryManagerComponent.generated.h"

class ULTItemTemplate;
class ULTItemInstance;
class ULTInventoryManagerComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLTOnInventoryChanged, ULTItemInstance*, ItemInstance, int32, StackCount, FIntPoint, SlotPosition);

/**
 * FLTInventoryEntry
 * 인벤토리 슬롯 엔트리 (단순 버전)
 */
USTRUCT(BlueprintType)
struct FLTInventoryEntry
{
	GENERATED_BODY()

	FLTInventoryEntry() {}

public:
	ULTItemInstance* GetItemInstance() const { return ItemInstance; }
	int32 GetStackCount() const { return StackCount; }
	FIntPoint GetSlotPosition() const { return SlotPosition; }

private:
	friend class ULTInventoryManagerComponent;

	UPROPERTY()
	TObjectPtr<ULTItemInstance> ItemInstance = nullptr;

	UPROPERTY()
	int32 StackCount = 0;

	UPROPERTY()
	FIntPoint SlotPosition = FIntPoint(-1, -1);
};

/**
 * ULTInventoryManagerComponent
 * 인벤토리 관리 컴포넌트 (기본 구조)
 */
UCLASS(BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class L1_API ULTInventoryManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULTInventoryManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void InitializeComponent() override;

public:
	//~ 기본 API

	/** 아이템 추가 (단순 버전) */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	ULTItemInstance* AddItem(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count = 1);

	/** 슬롯 위치로 아이템 조회 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	ULTItemInstance* GetItemAt(const FIntPoint& SlotPosition) const;

	/** 슬롯 위치로 스택 개수 조회 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetStackCountAt(const FIntPoint& SlotPosition) const;

	/** 아이템 추가 가능 여부 확인 (스택 병합 포함) */
	int32 CanAddItem(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count,
		TArray<FIntPoint>& OutSlotPositions, TArray<int32>& OutCounts) const;

	/** 아이템 추가 시도 (스택 병합 포함) */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 TryAddItem(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count);

	/** 기존 ItemInstance 추가 (장비 해제 시 사용) */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItemInstance(ULTItemInstance* ItemInstance, int32 Count = 1);

	/** 슬롯 위치의 아이템 제거 (장비 장착 시 사용) */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	ULTItemInstance* RemoveItemAt(const FIntPoint& SlotPosition);

	//~ 아이템 이동/병합 API (Step 11)

	/** 같은 인벤토리 내 이동/병합 가능 여부 확인 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 CanMoveOrMergeItem(const FIntPoint& FromSlotPos, const FIntPoint& ToSlotPos) const;

	/** 같은 인벤토리 내 이동/병합 수행 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool MoveOrMergeItem(const FIntPoint& FromSlotPos, const FIntPoint& ToSlotPos);

	/** 두 아이템 위치 교환 가능 여부 확인 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool CanSwapItems(const FIntPoint& SlotPosA, const FIntPoint& SlotPosB) const;

	/** 두 아이템 위치 교환 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SwapItems(const FIntPoint& SlotPosA, const FIntPoint& SlotPosB);

	/** 디버그 출력 */
	UFUNCTION(Exec)
	void PrintInventory();

	/** 디버그: 아이템 이동 */
	UFUNCTION(Exec)
	void MoveItem(int32 FromX, int32 FromY, int32 ToX, int32 ToY);

	/** 그리드 디버그 출력 */
	UFUNCTION(Exec)
	void PrintGrid();

public:
	//~ Getters
	const TArray<FLTInventoryEntry>& GetAllEntries() const { return Entries; }
	FIntPoint GetGridSize() const { return GridSize; }
	TArray<bool>& GetSlotChecks() { return SlotChecks; }

public:
	/** 인벤토리 변경 델리게이트 */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FLTOnInventoryChanged OnInventoryChanged;

public:
	//~ 슬롯 관리

	/** 슬롯 점유 표시 (TArray 버전) */
	void MarkSlotChecks(TArray<bool>& InSlotChecks, bool bIsUsing, const FIntPoint& SlotPos, const FIntPoint& SlotCount) const;

	/** 슬롯 점유 표시 (멤버 변수 버전) */
	void MarkSlotChecks(bool bIsUsing, const FIntPoint& SlotPos, const FIntPoint& SlotCount);

	/** 슬롯 비어있는지 확인 (TArray 버전) */
	bool IsEmpty(const TArray<bool>& InSlotChecks, const FIntPoint& SlotPos, const FIntPoint& SlotCount) const;

	/** 슬롯 비어있는지 확인 (멤버 변수 버전) */
	bool IsEmpty(const FIntPoint& SlotPos, const FIntPoint& SlotCount) const;

	/** 인덱스 변환: 2D → 1D */
	int32 ToIndex(const FIntPoint& SlotPos) const { return SlotPos.Y * GridSize.X + SlotPos.X; }

	/** 인덱스 변환: 1D → 2D */
	FIntPoint ToPosition(int32 Index) const { return FIntPoint(Index % GridSize.X, Index / GridSize.X); }

protected:
	/** 빈 슬롯 찾기 */
	bool FindEmptySlot(const FIntPoint& ItemSize, FIntPoint& OutSlotPosition) const;

	/** 슬롯이 비어있는지 확인 (기존 호환용) */
	bool IsSlotEmpty(const FIntPoint& SlotPosition, const FIntPoint& ItemSize) const;

private:
	/** 인벤토리 엔트리 배열 */
	UPROPERTY()
	TArray<FLTInventoryEntry> Entries;

	/** 그리드 크기 */
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FIntPoint GridSize = FIntPoint(8, 4);

	/** 슬롯 점유 상태 (true = 점유) */
	UPROPERTY()
	TArray<bool> SlotChecks;
};
