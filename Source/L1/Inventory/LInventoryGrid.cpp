// Copyright Epic Games, Inc. All Rights Reserved.

#include "Inventory/LInventoryGrid.h"
#include "Inventory/LInventoryItemInstance.h"
#include "Inventory/LInventoryItemDefinition.h"

FLInventoryGrid::FLInventoryGrid()
{
	InitializeGrid(10, 6); // 기본 10x6 그리드
}

FLInventoryGrid::FLInventoryGrid(int32 InWidth, int32 InHeight)
{
	InitializeGrid(InWidth, InHeight);
}

void FLInventoryGrid::InitializeGrid(int32 InWidth, int32 InHeight)
{
	Width = FMath::Clamp(InWidth, 1, 20);
	Height = FMath::Clamp(InHeight, 1, 20);

	// 모든 슬롯을 빈 상태로 초기화
	OccupiedSlots.Init(false, Width * Height);

	// 기존 아이템들 정리
	ItemSlots.Empty();
	NextSlotID = 0;
}

int32 FLInventoryGrid::ConvertPositionToIndex(int32 X, int32 Y) const
{
	// 2D 좌표를 1D 배열 인덱스로 변환 (행 우선 순서)
	// 예: 10x6 그리드에서 (3,2) -> 2*10 + 3 = 23번 인덱스
	return Y * Width + X;
}

FLInventoryGridPosition FLInventoryGrid::ConvertIndexToPosition(int32 Index) const
{
	// 1D 배열 인덱스를 2D 좌표로 변환
	if (Index < 0 || Index >= GetTotalSlots())
	{
		return FLInventoryGridPosition(-1, -1); // 무효한 위치
	}

	int32 X = Index % Width;
	int32 Y = Index / Width;
	return FLInventoryGridPosition(X, Y);
}

bool FLInventoryGrid::IsValidPosition(int32 X, int32 Y) const
{
	// 그리드 경계 내에 있는지 확인
	return X >= 0 && X < Width && Y >= 0 && Y < Height;
}

bool FLInventoryGrid::IsValidPosition(const FLInventoryGridPosition& Position) const
{
	return IsValidPosition(Position.X, Position.Y);
}

bool FLInventoryGrid::IsSlotOccupied(int32 X, int32 Y) const
{
	if (!IsValidPosition(X, Y))
	{
		return true; // 유효하지 않은 위치는 점유된 것으로 간주
	}

	int32 Index = ConvertPositionToIndex(X, Y);
	return IsSlotOccupied(Index);
}

bool FLInventoryGrid::IsSlotOccupied(const FLInventoryGridPosition& Position) const
{
	return IsSlotOccupied(Position.X, Position.Y);
}

bool FLInventoryGrid::IsSlotOccupied(int32 Index) const
{
	if (Index < 0 || Index >= OccupiedSlots.Num())
	{
		return true; // 범위를 벗어난 인덱스는 점유된 것으로 간주
	}

	return OccupiedSlots[Index];
}

bool FLInventoryGrid::IsAreaOccupied(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size) const
{
	// 멀티 슬롯 아이템이 차지할 영역이 모두 비어있는지 확인
	for (int32 Y = Position.Y; Y < Position.Y + Size.Height; ++Y)
	{
		for (int32 X = Position.X; X < Position.X + Size.Width; ++X)
		{
			if (IsSlotOccupied(X, Y))
			{
				return true; // 하나라도 점유되어 있으면 true
			}
		}
	}

	return false; // 모든 슬롯이 비어있음
}

bool FLInventoryGrid::CanPlaceItemAt(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size, int32 IgnoreSlotID) const
{
	// 1. 위치가 유효한지 확인
	if (!IsValidPosition(Position))
	{
		return false;
	}

	// 2. 아이템이 그리드 경계를 넘어가는지 확인
	if (Position.X + Size.Width > Width || Position.Y + Size.Height > Height)
	{
		return false;
	}

	// 3. 해당 영역이 비어있는지 확인 (IgnoreSlotID는 무시)
	for (int32 Y = Position.Y; Y < Position.Y + Size.Height; ++Y)
	{
		for (int32 X = Position.X; X < Position.X + Size.Width; ++X)
		{
			if (IsSlotOccupied(X, Y))
			{
				// IgnoreSlotID에 속한 슬롯인지 확인
				if (IgnoreSlotID != -1)
				{
					const FLInventorySlot* ExistingSlot = FindItemSlotAtPosition(FLInventoryGridPosition(X, Y));
					if (ExistingSlot && ExistingSlot->SlotID == IgnoreSlotID)
					{
						continue; // 무시할 슬롯이므로 계속 진행
					}
				}
				return false;
			}
		}
	}

	return true;
}

FLInventoryGridPosition FLInventoryGrid::FindBestPositionFor(const FLItemSlotSize& Size) const
{
	// 좌상단부터 우하단까지 스캔하여 첫 번째 빈 공간 찾기
	// 자동 정렬 효과를 위해 좌상단 우선 배치
	for (int32 Y = 0; Y <= Height - Size.Height; ++Y)
	{
		for (int32 X = 0; X <= Width - Size.Width; ++X)
		{
			FLInventoryGridPosition TestPosition(X, Y);
			if (CanPlaceItemAt(TestPosition, Size))
			{
				return TestPosition; // 첫 번째 적합한 위치 반환
			}
		}
	}

	return FLInventoryGridPosition(-1, -1); // 배치할 수 없음 (인벤토리 가득참)
}

void FLInventoryGrid::MarkSlotsOccupied(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size, int32 SlotID)
{
	// 아이템이 차지하는 모든 슬롯을 점유 상태로 마킹
	// 예: 2x3 아이템이면 총 6개 슬롯을 점유로 표시
	for (int32 Y = Position.Y; Y < Position.Y + Size.Height; ++Y)
	{
		for (int32 X = Position.X; X < Position.X + Size.Width; ++X)
		{
			if (IsValidPosition(X, Y))
			{
				int32 Index = ConvertPositionToIndex(X, Y);
				OccupiedSlots[Index] = true;
			}
		}
	}
}

void FLInventoryGrid::MarkSlotsFree(const FLInventoryGridPosition& Position, const FLItemSlotSize& Size)
{
	// 아이템이 차지했던 모든 슬롯을 빈 상태로 마킹
	for (int32 Y = Position.Y; Y < Position.Y + Size.Height; ++Y)
	{
		for (int32 X = Position.X; X < Position.X + Size.Width; ++X)
		{
			if (IsValidPosition(X, Y))
			{
				int32 Index = ConvertPositionToIndex(X, Y);
				OccupiedSlots[Index] = false;
			}
		}
	}
}

int32 FLInventoryGrid::AddItemSlot(ULInventoryItemInstance* ItemInstance, const FLInventoryGridPosition& Position, const FLItemSlotSize& Size, int32 StackCount)
{
	if (!IsValid(ItemInstance))
	{
		return -1;
	}

	// 배치 가능 여부 확인 (충돌 검사 포함)
	if (!CanPlaceItemAt(Position, Size))
	{
		return -1; // 충돌이나 경계 초과로 배치 불가
	}

	// 새 슬롯 ID 생성
	int32 NewSlotID = GenerateNextSlotID();

	// 아이템 슬롯 생성
	FLInventorySlot NewSlot;
	NewSlot.ItemInstance = ItemInstance;
	NewSlot.StackCount = StackCount;
	NewSlot.GridPosition = Position;
	NewSlot.SlotSize = Size;
	NewSlot.SlotID = NewSlotID;

	// 슬롯 추가
	ItemSlots.Add(NewSlotID, NewSlot);

	// 그리드에 점유 상태 마킹
	MarkSlotsOccupied(Position, Size, NewSlotID);

	return NewSlotID;
}

bool FLInventoryGrid::RemoveItemSlot(int32 SlotID)
{
	FLInventorySlot* Slot = ItemSlots.Find(SlotID);
	if (!Slot)
	{
		return false;
	}

	// 그리드에서 점유 해제
	MarkSlotsFree(Slot->GridPosition, Slot->SlotSize);

	// 슬롯 제거
	ItemSlots.Remove(SlotID);

	return true;
}

FLInventorySlot* FLInventoryGrid::FindItemSlot(int32 SlotID)
{
	return ItemSlots.Find(SlotID);
}

const FLInventorySlot* FLInventoryGrid::FindItemSlot(int32 SlotID) const
{
	return ItemSlots.Find(SlotID);
}

FLInventorySlot* FLInventoryGrid::FindItemSlotAtPosition(const FLInventoryGridPosition& Position)
{
	// 해당 위치에 있는 아이템 슬롯 찾기
	// 멀티 슬롯 아이템도 고려 (2x2 아이템의 어느 부분이든 클릭 가능)
	for (auto& SlotPair : ItemSlots)
	{
		FLInventorySlot& Slot = SlotPair.Value;

		// 아이템이 차지하는 영역 내에 위치가 있는지 확인
		if (Position.X >= Slot.GridPosition.X &&
			Position.X < Slot.GridPosition.X + Slot.SlotSize.Width &&
			Position.Y >= Slot.GridPosition.Y &&
			Position.Y < Slot.GridPosition.Y + Slot.SlotSize.Height)
		{
			return &Slot;
		}
	}

	return nullptr;
}

const FLInventorySlot* FLInventoryGrid::FindItemSlotAtPosition(const FLInventoryGridPosition& Position) const
{
	// const 버전
	for (const auto& SlotPair : ItemSlots)
	{
		const FLInventorySlot& Slot = SlotPair.Value;

		if (Position.X >= Slot.GridPosition.X &&
			Position.X < Slot.GridPosition.X + Slot.SlotSize.Width &&
			Position.Y >= Slot.GridPosition.Y &&
			Position.Y < Slot.GridPosition.Y + Slot.SlotSize.Height)
		{
			return &Slot;
		}
	}

	return nullptr;
}

int32 FLInventoryGrid::GetOccupiedSlotsCount() const
{
	int32 Count = 0;
	for (bool bOccupied : OccupiedSlots)
	{
		if (bOccupied)
		{
			++Count;
		}
	}
	return Count;
}

void FLInventoryGrid::ClearGrid()
{
	// 모든 슬롯을 빈 상태로 초기화
	for (int32 i = 0; i < OccupiedSlots.Num(); ++i)
	{
		OccupiedSlots[i] = false;
	}

	// 모든 아이템 슬롯 제거
	ItemSlots.Empty();
	NextSlotID = 0;
}

void FLInventoryGrid::PrintGridState() const
{
	UE_LOG(LogTemp, Warning, TEXT("=== 인벤토리 그리드 상태 (%dx%d) ==="), Width, Height);
	UE_LOG(LogTemp, Warning, TEXT("점유된 슬롯: %d/%d"), GetOccupiedSlotsCount(), GetTotalSlots());
	UE_LOG(LogTemp, Warning, TEXT("아이템 개수: %d"), ItemSlots.Num());

	// 그리드 시각화
	for (int32 Y = 0; Y < Height; ++Y)
	{
		FString RowString = TEXT("");
		for (int32 X = 0; X < Width; ++X)
		{
			if (IsSlotOccupied(X, Y))
			{
				RowString += TEXT("[X] ");
			}
			else
			{
				RowString += TEXT("[ ] ");
			}
		}
		UE_LOG(LogTemp, Warning, TEXT("Row %d: %s"), Y, *RowString);
	}
	UE_LOG(LogTemp, Warning, TEXT("================================"));
}