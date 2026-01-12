// Copyright Epic Games, Inc. All Rights Reserved.

#include "Item/Managers/LTEquipmentManagerComponent.h"
#include "Item/Managers/LTInventoryManagerComponent.h"
#include "Item/LTItemInstance.h"
#include "Item/LTItemTemplate.h"
#include "AbilitySystem/LAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "GameFramework/Character.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTEquipmentManagerComponent)

ULTEquipmentManagerComponent::ULTEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bWantsInitializeComponent = true;
}

void ULTEquipmentManagerComponent::InitializeComponent()
{
	Super::InitializeComponent();

	// 슬롯 배열 초기화 (Count 크기)
	const int32 SlotCount = static_cast<int32>(ELTEquipmentSlotType::Count);
	EquipmentSlots.SetNum(SlotCount);

	for (int32 i = 0; i < SlotCount; ++i)
	{
		EquipmentSlots[i].SlotType = static_cast<ELTEquipmentSlotType>(i);
	}
}

void ULTEquipmentManagerComponent::UninitializeComponent()
{
	// 모든 장비 해제 및 정리
	for (int32 i = 0; i < EquipmentSlots.Num(); ++i)
	{
		const ELTEquipmentSlotType slotType = static_cast<ELTEquipmentSlotType>(i);
		if (!IsSlotEmpty(slotType))
		{
			UnequipItem(slotType);
		}
	}

	Super::UninitializeComponent();
}

bool ULTEquipmentManagerComponent::EquipItem(ULTItemInstance* ItemInstance)
{
	if (!IsValid(ItemInstance))
	{
		return false;
	}

	// Fragment에서 장비 정보 가져오기
	const ULTItemFragment_Equippable* fragment = ItemInstance->FindFragmentByClass<ULTItemFragment_Equippable>();
	if (!IsValid(fragment))
	{
		UE_LOG(LogTemp, Warning, TEXT("EquipItem: ItemInstance has no Equippable fragment"));
		return false;
	}

	const ELTEquipmentSlotType slotType = fragment->SlotType;
	if (slotType == ELTEquipmentSlotType::None || slotType == ELTEquipmentSlotType::Count)
	{
		UE_LOG(LogTemp, Warning, TEXT("EquipItem: Invalid SlotType"));
		return false;
	}

	// 슬롯이 비어있지 않으면 먼저 해제
	if (!IsSlotEmpty(slotType))
	{
		UnequipItem(slotType);
	}

	const int32 slotIndex = static_cast<int32>(slotType);
	FLTEquipmentEntry& entry = EquipmentSlots[slotIndex];

	// 아이템 설정
	entry.ItemInstance = ItemInstance;

	// Actor 스폰
	entry.SpawnedActor = SpawnEquipmentActor(ItemInstance, fragment);

	// AbilitySet 부여
	if (fragment->AbilitySetToGrant)
	{
		GrantAbilitySet(slotType, fragment->AbilitySetToGrant);
	}

	// 델리게이트 브로드캐스트
	OnEquipmentChanged.Broadcast(slotType, ItemInstance, entry.SpawnedActor);

	UE_LOG(LogTemp, Log, TEXT("EquipItem: Equipped %s to slot %d"),
		*ItemInstance->GetTemplate()->DisplayName.ToString(), slotIndex);

	return true;
}

ULTItemInstance* ULTEquipmentManagerComponent::UnequipItem(ELTEquipmentSlotType SlotType)
{
	if (SlotType == ELTEquipmentSlotType::None || SlotType == ELTEquipmentSlotType::Count)
	{
		return nullptr;
	}

	const int32 slotIndex = static_cast<int32>(SlotType);
	if (!EquipmentSlots.IsValidIndex(slotIndex))
	{
		return nullptr;
	}

	FLTEquipmentEntry& entry = EquipmentSlots[slotIndex];
	if (!IsValid(entry.ItemInstance))
	{
		return nullptr;
	}

	ULTItemInstance* removedItem = entry.ItemInstance;

	// AbilitySet 제거
	RemoveAbilitySet(SlotType);

	// Actor 제거
	DestroyEquipmentActor(SlotType);

	// 엔트리 초기화
	entry.ItemInstance = nullptr;
	entry.SpawnedActor = nullptr;

	// 델리게이트 브로드캐스트
	OnEquipmentChanged.Broadcast(SlotType, nullptr, nullptr);

	UE_LOG(LogTemp, Log, TEXT("UnequipItem: Unequipped from slot %d"), slotIndex);

	return removedItem;
}

ULTItemInstance* ULTEquipmentManagerComponent::GetEquippedItem(ELTEquipmentSlotType SlotType) const
{
	if (SlotType == ELTEquipmentSlotType::None || SlotType == ELTEquipmentSlotType::Count)
	{
		return nullptr;
	}

	const int32 slotIndex = static_cast<int32>(SlotType);
	if (EquipmentSlots.IsValidIndex(slotIndex))
	{
		return EquipmentSlots[slotIndex].ItemInstance;
	}

	return nullptr;
}

AActor* ULTEquipmentManagerComponent::GetSpawnedActor(ELTEquipmentSlotType SlotType) const
{
	if (SlotType == ELTEquipmentSlotType::None || SlotType == ELTEquipmentSlotType::Count)
	{
		return nullptr;
	}

	const int32 slotIndex = static_cast<int32>(SlotType);
	if (EquipmentSlots.IsValidIndex(slotIndex))
	{
		return EquipmentSlots[slotIndex].SpawnedActor;
	}

	return nullptr;
}

bool ULTEquipmentManagerComponent::IsSlotEmpty(ELTEquipmentSlotType SlotType) const
{
	return GetEquippedItem(SlotType) == nullptr;
}

bool ULTEquipmentManagerComponent::CanEquipToSlot(ULTItemInstance* ItemInstance, ELTEquipmentSlotType SlotType) const
{
	if (!IsValid(ItemInstance))
	{
		return false;
	}

	const ULTItemFragment_Equippable* fragment = ItemInstance->FindFragmentByClass<ULTItemFragment_Equippable>();
	if (!IsValid(fragment))
	{
		return false;
	}

	return fragment->SlotType == SlotType;
}

void ULTEquipmentManagerComponent::PrintEquipment()
{
	UE_LOG(LogTemp, Log, TEXT("========== Equipment =========="));
	UE_LOG(LogTemp, Log, TEXT("Total Slots: %d"), EquipmentSlots.Num());

	for (int32 i = 0; i < EquipmentSlots.Num(); ++i)
	{
		const FLTEquipmentEntry& entry = EquipmentSlots[i];
		if (IsValid(entry.ItemInstance))
		{
			const ULTItemTemplate* itemTemplate = entry.ItemInstance->GetTemplate();
			FString itemName = IsValid(itemTemplate) ? itemTemplate->DisplayName.ToString() : TEXT("Unknown");
			UE_LOG(LogTemp, Log, TEXT("[%d] %s - Actor: %s"),
				i,
				*itemName,
				IsValid(entry.SpawnedActor) ? *entry.SpawnedActor->GetName() : TEXT("None"));
		}
		else
		{
			UE_LOG(LogTemp, Log, TEXT("[%d] Empty"), i);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("================================"));
}

bool ULTEquipmentManagerComponent::TryEquipFromInventory(ULTInventoryManagerComponent* Inventory, const FIntPoint& SlotPosition)
{
	UE_LOG(LogTemp, Log, TEXT("[EquipManager] TryEquipFromInventory called at (%d, %d)"), SlotPosition.X, SlotPosition.Y);

	if (!IsValid(Inventory))
	{
		UE_LOG(LogTemp, Warning, TEXT("[EquipManager] Inventory is null"));
		return false;
	}

	// 인벤토리에서 아이템 가져오기
	ULTItemInstance* itemInstance = Inventory->GetItemAt(SlotPosition);
	if (!IsValid(itemInstance))
	{
		UE_LOG(LogTemp, Warning, TEXT("[EquipManager] TryEquipFromInventory: No item at position (%d, %d)"),
			SlotPosition.X, SlotPosition.Y);
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("[EquipManager] Found item: %s, TemplateClass: %s"),
		*itemInstance->GetTemplate()->DisplayName.ToString(),
		*itemInstance->GetTemplateClass()->GetName());

	// Equippable Fragment 확인
	const ULTItemFragment_Equippable* fragment = itemInstance->FindFragmentByClass<ULTItemFragment_Equippable>();
	if (!IsValid(fragment))
	{
		UE_LOG(LogTemp, Warning, TEXT("[EquipManager] TryEquipFromInventory: Item has no Equippable fragment"));

		// 디버그: 모든 Fragment 출력
		const ULTItemTemplate* itemTemplate = itemInstance->GetTemplate();
		if (itemTemplate)
		{
			UE_LOG(LogTemp, Log, TEXT("[EquipManager] Item has %d fragments:"), itemTemplate->Fragments.Num());
			for (int32 i = 0; i < itemTemplate->Fragments.Num(); ++i)
			{
				const ULTItemFragment* frag = itemTemplate->Fragments[i];
				UE_LOG(LogTemp, Log, TEXT("[EquipManager]   [%d] %s"), i, IsValid(frag) ? *frag->GetClass()->GetName() : TEXT("NULL"));
			}
		}
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("[EquipManager] Found Equippable fragment, SlotType: %d"), static_cast<int32>(fragment->SlotType));

	// 슬롯이 이미 차있으면 먼저 인벤토리로 이동
	const ELTEquipmentSlotType slotType = fragment->SlotType;
	if (!IsSlotEmpty(slotType))
	{
		if (!TryUnequipToInventory(slotType, Inventory))
		{
			UE_LOG(LogTemp, Warning, TEXT("TryEquipFromInventory: Failed to unequip existing item to inventory"));
			return false;
		}
	}

	// 인벤토리에서 아이템 제거
	ULTItemInstance* removedItem = Inventory->RemoveItemAt(SlotPosition);
	if (!IsValid(removedItem))
	{
		UE_LOG(LogTemp, Warning, TEXT("TryEquipFromInventory: Failed to remove item from inventory"));
		return false;
	}

	// 장착
	return EquipItem(removedItem);
}

bool ULTEquipmentManagerComponent::TryUnequipToInventory(ELTEquipmentSlotType SlotType, ULTInventoryManagerComponent* Inventory)
{
	if (!IsValid(Inventory))
	{
		return false;
	}

	// 현재 장착된 아이템 확인
	ULTItemInstance* itemInstance = GetEquippedItem(SlotType);
	if (!IsValid(itemInstance))
	{
		UE_LOG(LogTemp, Warning, TEXT("TryUnequipToInventory: No item equipped in slot %d"), static_cast<int32>(SlotType));
		return false;
	}

	// 인벤토리에 공간이 있는지 확인
	const ULTItemTemplate* itemTemplate = itemInstance->GetTemplate();
	if (!IsValid(itemTemplate))
	{
		return false;
	}

	//FIntPoint testPosition;
	if (!Inventory->IsEmpty(FIntPoint(0, 0), itemTemplate->SlotCount))
	{
		// 빈 슬롯 찾기
		bool bFoundSlot = false;
		const FIntPoint gridSize = Inventory->GetGridSize();
		for (int32 y = 0; y <= gridSize.Y - itemTemplate->SlotCount.Y && !bFoundSlot; ++y)
		{
			for (int32 x = 0; x <= gridSize.X - itemTemplate->SlotCount.X; ++x)
			{
				if (Inventory->IsEmpty(FIntPoint(x, y), itemTemplate->SlotCount))
				{
					bFoundSlot = true;
					break;
				}
			}
		}

		if (!bFoundSlot)
		{
			UE_LOG(LogTemp, Warning, TEXT("TryUnequipToInventory: No space in inventory for item %s"),
				*itemTemplate->DisplayName.ToString());
			return false;
		}
	}

	// 장비 해제
	ULTItemInstance* unequippedItem = UnequipItem(SlotType);
	if (!IsValid(unequippedItem))
	{
		return false;
	}

	// 인벤토리에 추가
	if (!Inventory->AddItemInstance(unequippedItem, 1))
	{
		// 실패 시 다시 장착 (롤백)
		EquipItem(unequippedItem);
		return false;
	}

	return true;
}

AActor* ULTEquipmentManagerComponent::SpawnEquipmentActor(ULTItemInstance* ItemInstance, const ULTItemFragment_Equippable* Fragment)
{
	if (!IsValid(Fragment) || !Fragment->ActorToSpawn)
	{
		return nullptr;
	}

	AActor* ownerActor = GetOwner();
	if (!IsValid(ownerActor))
	{
		return nullptr;
	}

	UWorld* world = GetWorld();
	if (!IsValid(world))
	{
		return nullptr;
	}

	// Actor 스폰
	FActorSpawnParameters spawnParams;
	spawnParams.Owner = ownerActor;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* spawnedActor = world->SpawnActor<AActor>(Fragment->ActorToSpawn, spawnParams);
	if (!IsValid(spawnedActor))
	{
		return nullptr;
	}

	// 캐릭터의 메시에 부착
	if (ACharacter* character = Cast<ACharacter>(ownerActor))
	{
		if (USkeletalMeshComponent* meshComp = character->GetMesh())
		{
			spawnedActor->AttachToComponent(
				meshComp,
				FAttachmentTransformRules::SnapToTargetNotIncludingScale,
				Fragment->AttachSocket
			);

			// 상대 Transform 적용
			spawnedActor->SetActorRelativeTransform(Fragment->AttachTransform);
		}
	}

	return spawnedActor;
}

void ULTEquipmentManagerComponent::DestroyEquipmentActor(ELTEquipmentSlotType SlotType)
{
	const int32 slotIndex = static_cast<int32>(SlotType);
	if (!EquipmentSlots.IsValidIndex(slotIndex))
	{
		return;
	}

	FLTEquipmentEntry& entry = EquipmentSlots[slotIndex];
	if (IsValid(entry.SpawnedActor))
	{
		entry.SpawnedActor->Destroy();
		entry.SpawnedActor = nullptr;
	}
}

void ULTEquipmentManagerComponent::GrantAbilitySet(ELTEquipmentSlotType SlotType, const ULAbilitySet* AbilitySet)
{
	if (!IsValid(AbilitySet))
	{
		return;
	}

	ULAbilitySystemComponent* asc = GetAbilitySystemComponent();
	if (!IsValid(asc))
	{
		return;
	}

	const int32 slotIndex = static_cast<int32>(SlotType);
	if (!EquipmentSlots.IsValidIndex(slotIndex))
	{
		return;
	}

	FLTEquipmentEntry& entry = EquipmentSlots[slotIndex];
	AbilitySet->GiveToAbilitySystem(asc, &entry.GrantedHandles, this);
}

void ULTEquipmentManagerComponent::RemoveAbilitySet(ELTEquipmentSlotType SlotType)
{
	ULAbilitySystemComponent* asc = GetAbilitySystemComponent();
	if (!IsValid(asc))
	{
		return;
	}

	const int32 slotIndex = static_cast<int32>(SlotType);
	if (!EquipmentSlots.IsValidIndex(slotIndex))
	{
		return;
	}

	FLTEquipmentEntry& entry = EquipmentSlots[slotIndex];
	entry.GrantedHandles.TakeFromAbilitySystem(asc);
}

ULAbilitySystemComponent* ULTEquipmentManagerComponent::GetAbilitySystemComponent() const
{
	AActor* owner = GetOwner();
	if (!IsValid(owner))
	{
		return nullptr;
	}

	return Cast<ULAbilitySystemComponent>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(owner));
}
