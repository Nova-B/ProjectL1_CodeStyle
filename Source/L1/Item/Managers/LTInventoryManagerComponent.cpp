// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTInventoryManagerComponent.h"
#include "Item/LTItemTemplate.h"
#include "Item/LTItemInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTInventoryManagerComponent)

ULTInventoryManagerComponent::ULTInventoryManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bWantsInitializeComponent = true;
}

void ULTInventoryManagerComponent::InitializeComponent()
{
	Super::InitializeComponent();

	// SlotChecks 초기화
	const int32 TotalSlots = GridSize.X * GridSize.Y;
	SlotChecks.SetNum(TotalSlots);
	for (int32 i = 0; i < TotalSlots; ++i)
	{
		SlotChecks[i] = false;
	}
}

ULTItemInstance* ULTInventoryManagerComponent::AddItem(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count)
{
	if (!TemplateClass || Count <= 0)
	{
		return nullptr;
	}

	const ULTItemTemplate* Template = GetDefault<ULTItemTemplate>(TemplateClass);
	if (!Template)
	{
		return nullptr;
	}

	// 빈 슬롯 찾기
	FIntPoint SlotPosition;
	if (!FindEmptySlot(Template->SlotCount, SlotPosition))
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventoryManager] No empty slot available for item %s"), *Template->DisplayName.ToString());
		return nullptr;
	}

	// 아이템 인스턴스 생성
	ULTItemInstance* NewInstance = NewObject<ULTItemInstance>(GetOwner());
	NewInstance->Init(TemplateClass, Rarity);

	// 엔트리 생성 및 추가
	FLTInventoryEntry NewEntry;
	NewEntry.ItemInstance = NewInstance;
	NewEntry.StackCount = FMath::Min(Count, Template->MaxStackCount);
	NewEntry.SlotPosition = SlotPosition;
	Entries.Add(NewEntry);

	// 슬롯 점유 표시
	for (int32 Y = 0; Y < Template->SlotCount.Y; ++Y)
	{
		for (int32 X = 0; X < Template->SlotCount.X; ++X)
		{
			const int32 Index = (SlotPosition.Y + Y) * GridSize.X + (SlotPosition.X + X);
			if (Index >= 0 && Index < SlotChecks.Num())
			{
				SlotChecks[Index] = true;
			}
		}
	}

	// 델리게이트 브로드캐스트
	OnInventoryChanged.Broadcast(NewInstance, NewEntry.StackCount, SlotPosition);

	UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Added item %s at slot (%d, %d), count: %d"),
		*Template->DisplayName.ToString(), SlotPosition.X, SlotPosition.Y, NewEntry.StackCount);

	return NewInstance;
}

ULTItemInstance* ULTInventoryManagerComponent::GetItemAt(const FIntPoint& SlotPosition) const
{
	for (const FLTInventoryEntry& Entry : Entries)
	{
		if (Entry.SlotPosition == SlotPosition)
		{
			return Entry.ItemInstance;
		}
	}
	return nullptr;
}

int32 ULTInventoryManagerComponent::GetStackCountAt(const FIntPoint& SlotPosition) const
{
	for (const FLTInventoryEntry& Entry : Entries)
	{
		if (Entry.SlotPosition == SlotPosition)
		{
			return Entry.StackCount;
		}
	}
	return 0;
}

void ULTInventoryManagerComponent::PrintInventory()
{
	UE_LOG(LogTemp, Log, TEXT("========== Inventory =========="));
	UE_LOG(LogTemp, Log, TEXT("Grid Size: %d x %d"), GridSize.X, GridSize.Y);
	UE_LOG(LogTemp, Log, TEXT("Total Entries: %d"), Entries.Num());

	for (int32 i = 0; i < Entries.Num(); ++i)
	{
		const FLTInventoryEntry& Entry = Entries[i];
		if (IsValid(Entry.ItemInstance))
		{
			const ULTItemTemplate* Template = Entry.ItemInstance->GetTemplate();
			FString ItemName = IsValid(Template) ? Template->DisplayName.ToString() : TEXT("Unknown");
			UE_LOG(LogTemp, Log, TEXT("[%d] %s - Count: %d, Pos: (%d, %d), Rarity: %d"),
				i, *ItemName, Entry.StackCount, Entry.SlotPosition.X, Entry.SlotPosition.Y,
				static_cast<int32>(Entry.ItemInstance->GetItemRarity()));
		}
	}

	UE_LOG(LogTemp, Log, TEXT("==============================="));
}

bool ULTInventoryManagerComponent::FindEmptySlot(const FIntPoint& ItemSize, FIntPoint& OutSlotPosition) const
{
	for (int32 Y = 0; Y <= GridSize.Y - ItemSize.Y; ++Y)
	{
		for (int32 X = 0; X <= GridSize.X - ItemSize.X; ++X)
		{
			FIntPoint TestPosition(X, Y);
			if (IsSlotEmpty(TestPosition, ItemSize))
			{
				OutSlotPosition = TestPosition;
				return true;
			}
		}
	}
	return false;
}

bool ULTInventoryManagerComponent::IsSlotEmpty(const FIntPoint& SlotPosition, const FIntPoint& ItemSize) const
{
	return IsEmpty(SlotChecks, SlotPosition, ItemSize);
}

void ULTInventoryManagerComponent::MarkSlotChecks(TArray<bool>& InSlotChecks, bool bIsUsing, const FIntPoint& SlotPos, const FIntPoint& SlotCount) const
{
	if (SlotPos.X < 0 || SlotPos.Y < 0)
	{
		return;
	}

	if (SlotPos.X + SlotCount.X > GridSize.X || SlotPos.Y + SlotCount.Y > GridSize.Y)
	{
		return;
	}

	const FIntPoint StartSlotPos = SlotPos;
	const FIntPoint EndSlotPos = SlotPos + SlotCount;

	for (int32 Y = StartSlotPos.Y; Y < EndSlotPos.Y; ++Y)
	{
		for (int32 X = StartSlotPos.X; X < EndSlotPos.X; ++X)
		{
			const int32 Index = Y * GridSize.X + X;
			if (InSlotChecks.IsValidIndex(Index))
			{
				InSlotChecks[Index] = bIsUsing;
			}
		}
	}
}

void ULTInventoryManagerComponent::MarkSlotChecks(bool bIsUsing, const FIntPoint& SlotPos, const FIntPoint& SlotCount)
{
	MarkSlotChecks(SlotChecks, bIsUsing, SlotPos, SlotCount);
}

bool ULTInventoryManagerComponent::IsEmpty(const TArray<bool>& InSlotChecks, const FIntPoint& SlotPos, const FIntPoint& SlotCount) const
{
	if (SlotPos.X < 0 || SlotPos.Y < 0)
	{
		return false;
	}

	if (SlotPos.X + SlotCount.X > GridSize.X || SlotPos.Y + SlotCount.Y > GridSize.Y)
	{
		return false;
	}

	const FIntPoint StartSlotPos = SlotPos;
	const FIntPoint EndSlotPos = SlotPos + SlotCount;

	for (int32 Y = StartSlotPos.Y; Y < EndSlotPos.Y; ++Y)
	{
		for (int32 X = StartSlotPos.X; X < EndSlotPos.X; ++X)
		{
			const int32 Index = Y * GridSize.X + X;
			if (!InSlotChecks.IsValidIndex(Index) || InSlotChecks[Index])
			{
				return false;
			}
		}
	}
	return true;
}

bool ULTInventoryManagerComponent::IsEmpty(const FIntPoint& SlotPos, const FIntPoint& SlotCount) const
{
	return IsEmpty(SlotChecks, SlotPos, SlotCount);
}

int32 ULTInventoryManagerComponent::CanAddItem(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count,
	TArray<FIntPoint>& OutSlotPositions, TArray<int32>& OutCounts) const
{
	OutSlotPositions.Reset();
	OutCounts.Reset();

	if (!TemplateClass || Count <= 0)
	{
		return 0;
	}

	const ULTItemTemplate* Template = GetDefault<ULTItemTemplate>(TemplateClass);
	if (!Template)
	{
		return 0;
	}

	int32 LeftCount = Count;

	// 1. 스택 병합 시도 (MaxStackCount > 1인 경우)
	if (Template->MaxStackCount > 1)
	{
		for (const FLTInventoryEntry& Entry : Entries)
		{
			const ULTItemInstance* ItemInstance = Entry.GetItemInstance();
			if (!IsValid(ItemInstance))
			{
				continue;
			}

			// 같은 TemplateClass인지 확인
			if (ItemInstance->GetTemplateClass() != TemplateClass)
			{
				continue;
			}

			// 같은 레어도인지 확인
			if (ItemInstance->GetItemRarity() != Rarity)
			{
				continue;
			}

			// 스택 가능한 개수 계산
			const int32 CurrentCount = Entry.GetStackCount();
			const int32 AddableCount = FMath::Min(CurrentCount + LeftCount, Template->MaxStackCount) - CurrentCount;

			if (AddableCount > 0)
			{
				OutSlotPositions.Add(Entry.GetSlotPosition());
				OutCounts.Add(AddableCount);
				LeftCount -= AddableCount;

				if (LeftCount == 0)
				{
					return Count;
				}
			}
		}
	}

	// 2. 빈 슬롯에 새로 배치
	const FIntPoint& ItemSlotCount = Template->SlotCount;
	TArray<bool> TempSlotChecks = SlotChecks;

	const FIntPoint EndSlotPos = GridSize - ItemSlotCount;

	for (int32 Y = 0; Y <= EndSlotPos.Y; ++Y)
	{
		for (int32 X = 0; X <= EndSlotPos.X; ++X)
		{
			const int32 Index = Y * GridSize.X + X;
			if (!TempSlotChecks.IsValidIndex(Index) || TempSlotChecks[Index])
			{
				continue;
			}

			const FIntPoint SlotPos(X, Y);
			if (IsEmpty(TempSlotChecks, SlotPos, ItemSlotCount))
			{
				MarkSlotChecks(TempSlotChecks, true, SlotPos, ItemSlotCount);

				const int32 AddCount = FMath::Min(LeftCount, Template->MaxStackCount);
				OutSlotPositions.Add(SlotPos);
				OutCounts.Add(AddCount);

				LeftCount -= AddCount;

				if (LeftCount == 0)
				{
					return Count;
				}
			}
		}
	}

	return Count - LeftCount;
}

int32 ULTInventoryManagerComponent::TryAddItem(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count)
{
	if (!TemplateClass || Count <= 0)
	{
		return 0;
	}

	const ULTItemTemplate* Template = GetDefault<ULTItemTemplate>(TemplateClass);
	if (!Template)
	{
		return 0;
	}

	TArray<FIntPoint> SlotPositions;
	TArray<int32> Counts;

	const int32 AddableCount = CanAddItem(TemplateClass, Rarity, Count, SlotPositions, Counts);
	if (AddableCount <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventoryManager] Cannot add item %s - no space available"), *Template->DisplayName.ToString());
		return 0;
	}

	// 실제 아이템 추가
	for (int32 i = 0; i < SlotPositions.Num(); ++i)
	{
		const FIntPoint& SlotPos = SlotPositions[i];
		const int32 AddCount = Counts[i];

		// 기존 엔트리에 스택 병합 시도
		bool bMerged = false;
		for (FLTInventoryEntry& Entry : Entries)
		{
			if (Entry.GetSlotPosition() == SlotPos && IsValid(Entry.GetItemInstance()))
			{
				Entry.StackCount += AddCount;
				OnInventoryChanged.Broadcast(Entry.ItemInstance, Entry.StackCount, SlotPos);
				bMerged = true;

				UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Merged %d items to %s at (%d, %d), total: %d"),
					AddCount, *Template->DisplayName.ToString(), SlotPos.X, SlotPos.Y, Entry.StackCount);
				break;
			}
		}

		// 새 슬롯에 배치
		if (!bMerged)
		{
			ULTItemInstance* NewInstance = NewObject<ULTItemInstance>(GetOwner());
			NewInstance->Init(TemplateClass, Rarity);

			FLTInventoryEntry NewEntry;
			NewEntry.ItemInstance = NewInstance;
			NewEntry.StackCount = AddCount;
			NewEntry.SlotPosition = SlotPos;
			Entries.Add(NewEntry);

			MarkSlotChecks(true, SlotPos, Template->SlotCount);
			OnInventoryChanged.Broadcast(NewInstance, AddCount, SlotPos);

			UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Added %d items of %s at (%d, %d)"),
				AddCount, *Template->DisplayName.ToString(), SlotPos.X, SlotPos.Y);
		}
	}

	return AddableCount;
}

bool ULTInventoryManagerComponent::AddItemInstance(ULTItemInstance* ItemInstance, int32 Count)
{
	if (!IsValid(ItemInstance) || Count <= 0)
	{
		return false;
	}

	const ULTItemTemplate* Template = ItemInstance->GetTemplate();
	if (!IsValid(Template))
	{
		return false;
	}

	// 빈 슬롯 찾기
	FIntPoint SlotPosition;
	if (!FindEmptySlot(Template->SlotCount, SlotPosition))
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventoryManager] No empty slot available for item instance %s"),
			*Template->DisplayName.ToString());
		return false;
	}

	// 엔트리 생성 및 추가
	FLTInventoryEntry NewEntry;
	NewEntry.ItemInstance = ItemInstance;
	NewEntry.StackCount = FMath::Min(Count, Template->MaxStackCount);
	NewEntry.SlotPosition = SlotPosition;
	Entries.Add(NewEntry);

	// 슬롯 점유 표시
	MarkSlotChecks(true, SlotPosition, Template->SlotCount);

	// 델리게이트 브로드캐스트
	OnInventoryChanged.Broadcast(ItemInstance, NewEntry.StackCount, SlotPosition);

	UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Added item instance %s at slot (%d, %d), count: %d"),
		*Template->DisplayName.ToString(), SlotPosition.X, SlotPosition.Y, NewEntry.StackCount);

	return true;
}

ULTItemInstance* ULTInventoryManagerComponent::RemoveItemAt(const FIntPoint& SlotPosition)
{
	for (int32 i = 0; i < Entries.Num(); ++i)
	{
		FLTInventoryEntry& Entry = Entries[i];
		if (Entry.SlotPosition == SlotPosition && IsValid(Entry.ItemInstance))
		{
			ULTItemInstance* RemovedInstance = Entry.ItemInstance;
			const ULTItemTemplate* Template = RemovedInstance->GetTemplate();

			// 슬롯 점유 해제
			if (IsValid(Template))
			{
				MarkSlotChecks(false, SlotPosition, Template->SlotCount);
			}

			// 엔트리 제거
			Entries.RemoveAt(i);

			// 델리게이트 브로드캐스트 (nullptr로 제거 알림)
			OnInventoryChanged.Broadcast(nullptr, 0, SlotPosition);

			UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Removed item at slot (%d, %d)"),
				SlotPosition.X, SlotPosition.Y);

			return RemovedInstance;
		}
	}

	return nullptr;
}

void ULTInventoryManagerComponent::PrintGrid()
{
	UE_LOG(LogTemp, Log, TEXT("========== Inventory Grid =========="));
	UE_LOG(LogTemp, Log, TEXT("Grid Size: %d x %d"), GridSize.X, GridSize.Y);

	FString GridLine;
	for (int32 Y = 0; Y < GridSize.Y; ++Y)
	{
		GridLine.Empty();
		for (int32 X = 0; X < GridSize.X; ++X)
		{
			const int32 Index = Y * GridSize.X + X;
			if (SlotChecks.IsValidIndex(Index) && SlotChecks[Index])
			{
				GridLine += TEXT("[X]");
			}
			else
			{
				GridLine += TEXT("[ ]");
			}
		}
		UE_LOG(LogTemp, Log, TEXT("%s"), *GridLine);
	}

	UE_LOG(LogTemp, Log, TEXT("====================================="));
}

int32 ULTInventoryManagerComponent::CanMoveOrMergeItem(const FIntPoint& FromSlotPos, const FIntPoint& ToSlotPos) const
{
	// 범위 검사
	if (FromSlotPos.X < 0 || FromSlotPos.Y < 0 || FromSlotPos.X >= GridSize.X || FromSlotPos.Y >= GridSize.Y)
	{
		return 0;
	}

	if (ToSlotPos.X < 0 || ToSlotPos.Y < 0 || ToSlotPos.X >= GridSize.X || ToSlotPos.Y >= GridSize.Y)
	{
		return 0;
	}

	// 같은 위치면 그대로 반환
	if (FromSlotPos == ToSlotPos)
	{
		return GetStackCountAt(FromSlotPos);
	}

	// From 위치에 아이템이 있는지 확인
	const ULTItemInstance* FromItemInstance = GetItemAt(FromSlotPos);
	const int32 FromStackCount = GetStackCountAt(FromSlotPos);

	if (!IsValid(FromItemInstance) || FromStackCount <= 0)
	{
		return 0;
	}

	const ULTItemTemplate* FromTemplate = FromItemInstance->GetTemplate();
	if (!IsValid(FromTemplate))
	{
		return 0;
	}

	// To 위치에 아이템이 있는지 확인
	const ULTItemInstance* ToItemInstance = GetItemAt(ToSlotPos);
	const int32 ToStackCount = GetStackCountAt(ToSlotPos);

	if (IsValid(ToItemInstance))
	{
		// To 위치에 아이템이 있으면 병합 시도
		// 같은 Template이고 같은 Rarity여야 병합 가능
		if (FromItemInstance->GetTemplateClass() != ToItemInstance->GetTemplateClass())
		{
			return 0;
		}

		if (FromItemInstance->GetItemRarity() != ToItemInstance->GetItemRarity())
		{
			return 0;
		}

		// 스택 불가능한 아이템이면 병합 불가
		if (FromTemplate->MaxStackCount < 2)
		{
			return 0;
		}

		// 병합 가능한 개수 계산
		return FMath::Min(FromStackCount + ToStackCount, FromTemplate->MaxStackCount) - ToStackCount;
	}
	else
	{
		// To 위치가 비어있으면 이동 가능 여부 확인
		const FIntPoint& ItemSlotCount = FromTemplate->SlotCount;

		// 경계 검사
		if (ToSlotPos.X + ItemSlotCount.X > GridSize.X || ToSlotPos.Y + ItemSlotCount.Y > GridSize.Y)
		{
			return 0;
		}

		// 같은 인벤토리 내 이동이므로 From 영역을 임시로 비우고 확인
		TArray<bool> TempSlotChecks = SlotChecks;
		MarkSlotChecks(TempSlotChecks, false, FromSlotPos, ItemSlotCount);

		return IsEmpty(TempSlotChecks, ToSlotPos, ItemSlotCount) ? FromStackCount : 0;
	}
}

bool ULTInventoryManagerComponent::MoveOrMergeItem(const FIntPoint& FromSlotPos, const FIntPoint& ToSlotPos)
{
	const int32 MovableCount = CanMoveOrMergeItem(FromSlotPos, ToSlotPos);
	if (MovableCount <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventoryManager] Cannot move item from (%d, %d) to (%d, %d)"),
			FromSlotPos.X, FromSlotPos.Y, ToSlotPos.X, ToSlotPos.Y);
		return false;
	}

	// 같은 위치면 아무것도 안함
	if (FromSlotPos == ToSlotPos)
	{
		return true;
	}

	// From 엔트리 찾기
	int32 FromEntryIndex = INDEX_NONE;
	for (int32 i = 0; i < Entries.Num(); ++i)
	{
		if (Entries[i].SlotPosition == FromSlotPos)
		{
			FromEntryIndex = i;
			break;
		}
	}

	if (FromEntryIndex == INDEX_NONE)
	{
		return false;
	}

	FLTInventoryEntry& FromEntry = Entries[FromEntryIndex];
	ULTItemInstance* FromItemInstance = FromEntry.ItemInstance;
	const int32 FromStackCount = FromEntry.StackCount;
	const ULTItemTemplate* FromTemplate = FromItemInstance->GetTemplate();

	// To 엔트리 찾기
	int32 ToEntryIndex = INDEX_NONE;
	for (int32 i = 0; i < Entries.Num(); ++i)
	{
		if (Entries[i].SlotPosition == ToSlotPos)
		{
			ToEntryIndex = i;
			break;
		}
	}

	if (ToEntryIndex != INDEX_NONE)
	{
		// 병합 처리
		FLTInventoryEntry& ToEntry = Entries[ToEntryIndex];
		ToEntry.StackCount += MovableCount;
		FromEntry.StackCount -= MovableCount;

		// From 스택이 0이 되면 제거
		if (FromEntry.StackCount <= 0)
		{
			MarkSlotChecks(false, FromSlotPos, FromTemplate->SlotCount);
			Entries.RemoveAt(FromEntryIndex);
			OnInventoryChanged.Broadcast(nullptr, 0, FromSlotPos);
		}
		else
		{
			OnInventoryChanged.Broadcast(FromItemInstance, FromEntry.StackCount, FromSlotPos);
		}

		OnInventoryChanged.Broadcast(ToEntry.ItemInstance, ToEntry.StackCount, ToSlotPos);

		UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Merged %d items from (%d, %d) to (%d, %d)"),
			MovableCount, FromSlotPos.X, FromSlotPos.Y, ToSlotPos.X, ToSlotPos.Y);
	}
	else
	{
		// 이동 처리
		// 기존 위치 슬롯 해제
		MarkSlotChecks(false, FromSlotPos, FromTemplate->SlotCount);

		// 새 위치로 이동
		FromEntry.SlotPosition = ToSlotPos;

		// 새 위치 슬롯 점유
		MarkSlotChecks(true, ToSlotPos, FromTemplate->SlotCount);

		OnInventoryChanged.Broadcast(nullptr, 0, FromSlotPos);
		OnInventoryChanged.Broadcast(FromItemInstance, FromStackCount, ToSlotPos);

		UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Moved item from (%d, %d) to (%d, %d)"),
			FromSlotPos.X, FromSlotPos.Y, ToSlotPos.X, ToSlotPos.Y);
	}

	return true;
}

bool ULTInventoryManagerComponent::CanSwapItems(const FIntPoint& SlotPosA, const FIntPoint& SlotPosB) const
{
	// 범위 검사
	if (SlotPosA.X < 0 || SlotPosA.Y < 0 || SlotPosA.X >= GridSize.X || SlotPosA.Y >= GridSize.Y)
	{
		return false;
	}

	if (SlotPosB.X < 0 || SlotPosB.Y < 0 || SlotPosB.X >= GridSize.X || SlotPosB.Y >= GridSize.Y)
	{
		return false;
	}

	// 같은 위치면 교환 불필요
	if (SlotPosA == SlotPosB)
	{
		return false;
	}

	// 양쪽 모두 아이템이 있어야 교환 가능
	const ULTItemInstance* ItemA = GetItemAt(SlotPosA);
	const ULTItemInstance* ItemB = GetItemAt(SlotPosB);

	if (!IsValid(ItemA) || !IsValid(ItemB))
	{
		return false;
	}

	const ULTItemTemplate* TemplateA = ItemA->GetTemplate();
	const ULTItemTemplate* TemplateB = ItemB->GetTemplate();

	if (!IsValid(TemplateA) || !IsValid(TemplateB))
	{
		return false;
	}

	// 각 아이템이 상대방 위치에 들어갈 수 있는지 확인
	// A 위치에 B가 들어갈 수 있는지
	if (SlotPosA.X + TemplateB->SlotCount.X > GridSize.X || SlotPosA.Y + TemplateB->SlotCount.Y > GridSize.Y)
	{
		return false;
	}

	// B 위치에 A가 들어갈 수 있는지
	if (SlotPosB.X + TemplateA->SlotCount.X > GridSize.X || SlotPosB.Y + TemplateA->SlotCount.Y > GridSize.Y)
	{
		return false;
	}

	// 두 아이템 영역을 모두 비운 상태에서 각각 상대방 위치에 들어갈 수 있는지 확인
	TArray<bool> TempSlotChecks = SlotChecks;
	MarkSlotChecks(TempSlotChecks, false, SlotPosA, TemplateA->SlotCount);
	MarkSlotChecks(TempSlotChecks, false, SlotPosB, TemplateB->SlotCount);

	// A 위치에 B가 들어갈 수 있는지
	if (!IsEmpty(TempSlotChecks, SlotPosA, TemplateB->SlotCount))
	{
		return false;
	}

	// B 위치에 A가 들어갈 수 있는지
	if (!IsEmpty(TempSlotChecks, SlotPosB, TemplateA->SlotCount))
	{
		return false;
	}

	return true;
}

bool ULTInventoryManagerComponent::SwapItems(const FIntPoint& SlotPosA, const FIntPoint& SlotPosB)
{
	if (!CanSwapItems(SlotPosA, SlotPosB))
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventoryManager] Cannot swap items at (%d, %d) and (%d, %d)"),
			SlotPosA.X, SlotPosA.Y, SlotPosB.X, SlotPosB.Y);
		return false;
	}

	// 엔트리 인덱스 찾기
	int32 IndexA = INDEX_NONE;
	int32 IndexB = INDEX_NONE;

	for (int32 i = 0; i < Entries.Num(); ++i)
	{
		if (Entries[i].SlotPosition == SlotPosA)
		{
			IndexA = i;
		}
		else if (Entries[i].SlotPosition == SlotPosB)
		{
			IndexB = i;
		}

		if (IndexA != INDEX_NONE && IndexB != INDEX_NONE)
		{
			break;
		}
	}

	if (IndexA == INDEX_NONE || IndexB == INDEX_NONE)
	{
		return false;
	}

	FLTInventoryEntry& EntryA = Entries[IndexA];
	FLTInventoryEntry& EntryB = Entries[IndexB];

	const ULTItemTemplate* TemplateA = EntryA.ItemInstance->GetTemplate();
	const ULTItemTemplate* TemplateB = EntryB.ItemInstance->GetTemplate();

	// 기존 슬롯 해제
	MarkSlotChecks(false, SlotPosA, TemplateA->SlotCount);
	MarkSlotChecks(false, SlotPosB, TemplateB->SlotCount);

	// 위치 교환
	EntryA.SlotPosition = SlotPosB;
	EntryB.SlotPosition = SlotPosA;

	// 새 슬롯 점유
	MarkSlotChecks(true, SlotPosB, TemplateA->SlotCount);
	MarkSlotChecks(true, SlotPosA, TemplateB->SlotCount);

	// 델리게이트 브로드캐스트
	OnInventoryChanged.Broadcast(EntryB.ItemInstance, EntryB.StackCount, SlotPosA);
	OnInventoryChanged.Broadcast(EntryA.ItemInstance, EntryA.StackCount, SlotPosB);

	UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] Swapped items at (%d, %d) and (%d, %d)"),
		SlotPosA.X, SlotPosA.Y, SlotPosB.X, SlotPosB.Y);

	return true;
}

void ULTInventoryManagerComponent::MoveItem(int32 FromX, int32 FromY, int32 ToX, int32 ToY)
{
	const FIntPoint FromPos(FromX, FromY);
	const FIntPoint ToPos(ToX, ToY);

	UE_LOG(LogTemp, Log, TEXT("[LTInventoryManager] MoveItem command: from (%d, %d) to (%d, %d)"),
		FromX, FromY, ToX, ToY);

	// 먼저 이동/병합 시도
	if (CanMoveOrMergeItem(FromPos, ToPos) > 0)
	{
		MoveOrMergeItem(FromPos, ToPos);
	}
	// 이동이 안되면 교환 시도
	else if (CanSwapItems(FromPos, ToPos))
	{
		SwapItems(FromPos, ToPos);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTInventoryManager] Cannot move or swap items"));
	}

	// 결과 출력
	PrintGrid();
}
