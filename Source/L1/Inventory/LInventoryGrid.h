// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "LInventoryTypes.h"
#include "LInventoryGrid.generated.h"

class ULInventoryItemInstance;
class ULInventoryItemDefinition;

/**
 * 그리드 기반 인벤토리 시스템의 핵심 데이터 구조
 * Grid-based inventory system core data structure
 */
USTRUCT(BlueprintType)
struct L1_API FLInventoryGrid
{
	GENERATED_BODY()

public:
	FLInventoryGrid();
	FLInventoryGrid(int32 InWidth, int32 InHeight);

	// 그리드 크기
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	int32 Width = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	int32 Height = 6;

private:
	// 점유된 슬롯 상태 (true = 점유됨, false = 빈 슬롯)
	UPROPERTY()
	TArray<bool> OccupiedSlots;

	// 슬롯 ID와 아이템 슬롯 정보 매핑
	UPROPERTY()
	TMap<int32, FLInventorySlot> ItemSlots;

	// 다음에 할당할 슬롯 ID
	UPROPERTY()
	int32 NextSlotID = 0;

public:
	// 그리드 초기화
	void InitializeGrid(int32 InWidth, int32 InHeight);

	// 좌표 변환 유틸리티
	// 2D 좌표를 1D 배열 인덱스로 변환
	int32 ConvertPositionToIndex(int32 X, int32 Y) const;
	// 1D 인덱스를 2D 좌표로 변환
	FLInventoryGridPosition ConvertIndexToPosition(int32 Index) const;

	// 유효성 검사 - 그리드 경계 내에 있는지 확인
	bool IsValidPosition(int32 X, int32 Y) const;
	bool IsValidPosition(const FLInventoryGridPosition& Position) const;

	// 슬롯 상태 확인 - 해당 위치가 이미 점유되었는지 확인
	bool IsSlotOccupied(int32 X, int32 Y) const;
	bool IsSlotOccupied(const FLInventoryGridPosition& Position) const;
	bool IsSlotOccupied(int32 Index) const;

	// 영역 점유 상태 확인 (멀티 슬롯 아이템용)
	bool IsAreaOccupied(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size) const;

	// 아이템 배치 가능 여부 확인 - 충돌 검사 포함
	bool CanPlaceItemAt(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size, int32 IgnoreSlotID = -1) const;

	// 자동 배치를 위한 최적 위치 찾기 - 좌상단부터 스캔
	FLInventoryGridPosition FindBestPositionFor(const FLItemSlotSize& Size) const;

	// 슬롯 점유 상태 관리
	// 아이템이 차지하는 모든 슬롯을 점유 상태로 변경
	void MarkSlotsOccupied(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size, int32 SlotID);
	// 아이템이 차지했던 슬롯들을 빈 상태로 변경
	void MarkSlotsFree(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size);

	// 아이템 슬롯 관리
	// 새 아이템 추가 - 슬롯 ID 반환
	int32 AddItemSlot(ULInventoryItemInstance* ItemInstance, const FLInventoryGridPosition& Position, const FLItemSlotSize& Size, int32 StackCount = 1);
	// 아이템 제거
	bool RemoveItemSlot(int32 SlotID);
	FLInventorySlot* FindItemSlot(int32 SlotID);
	const FLInventorySlot* FindItemSlot(int32 SlotID) const;

	// 위치로 아이템 슬롯 찾기
	FLInventorySlot* FindItemSlotAtPosition(const FLInventoryGridPosition& Position);
	const FLInventorySlot* FindItemSlotAtPosition(const FLInventoryGridPosition& Position) const;

	// 그리드 정보 조회
	int32 GetTotalSlots() const { return Width * Height; }
	int32 GetOccupiedSlotsCount() const;
	int32 GetFreeSlots() const { return GetTotalSlots() - GetOccupiedSlotsCount(); }

	// 모든 아이템 슬롯 반환
	const TMap<int32, FLInventorySlot>& GetAllItemSlots() const { return ItemSlots; }

	// 그리드 초기화
	void ClearGrid();

	// 디버그 출력 - 그리드 상태 시각화
	void PrintGridState() const;

private:
	// 다음 슬롯 ID 생성
	int32 GenerateNextSlotID() { return ++NextSlotID; }
};