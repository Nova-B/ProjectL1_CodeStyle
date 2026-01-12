// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Item/Fragments/LTItemFragment_Equippable.h"
#include "AbilitySystem/LAbilitySet.h"
#include "LTEquipmentManagerComponent.generated.h"

class ULTItemInstance;
class ULTInventoryManagerComponent;
class ULAbilitySystemComponent;
class ULTEquipmentManagerComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FLTOnEquipmentChanged, ELTEquipmentSlotType, SlotType, ULTItemInstance*, ItemInstance, AActor*, SpawnedActor);

/**
 * FLTEquipmentEntry
 * 장비 슬롯 엔트리 (단순 버전)
 */
USTRUCT(BlueprintType)
struct FLTEquipmentEntry
{
	GENERATED_BODY()

	FLTEquipmentEntry() {}

public:
	ULTItemInstance* GetItemInstance() const { return ItemInstance; }
	AActor* GetSpawnedActor() const { return SpawnedActor; }
	ELTEquipmentSlotType GetSlotType() const { return SlotType; }

private:
	friend class ULTEquipmentManagerComponent;

	UPROPERTY()
	ELTEquipmentSlotType SlotType = ELTEquipmentSlotType::None;

	UPROPERTY()
	TObjectPtr<ULTItemInstance> ItemInstance = nullptr;

	UPROPERTY()
	TObjectPtr<AActor> SpawnedActor = nullptr;

	/** Ability Set 부여 핸들 (해제 시 필요) */
	UPROPERTY()
	FLAbilitySet_GrantedHandles GrantedHandles;
};

/**
 * ULTEquipmentManagerComponent
 * 장비 관리 컴포넌트 (기본 구조)
 * 캐릭터에 부착하여 장비 슬롯을 관리
 */
UCLASS(BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class L1_API ULTEquipmentManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULTEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void InitializeComponent() override;
	virtual void UninitializeComponent() override;

public:
	//~ 기본 API

	/** 아이템 장착 (ItemInstance에서 Fragment 정보 사용) */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool EquipItem(ULTItemInstance* ItemInstance);

	/** 슬롯에서 아이템 해제 (ItemInstance 반환) */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	ULTItemInstance* UnequipItem(ELTEquipmentSlotType SlotType);

	/** 특정 슬롯의 장착 아이템 조회 */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	ULTItemInstance* GetEquippedItem(ELTEquipmentSlotType SlotType) const;

	/** 특정 슬롯의 스폰된 Actor 조회 */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	AActor* GetSpawnedActor(ELTEquipmentSlotType SlotType) const;

	/** 슬롯이 비어있는지 확인 */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool IsSlotEmpty(ELTEquipmentSlotType SlotType) const;

	/** 아이템을 특정 슬롯에 장착 가능한지 확인 */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool CanEquipToSlot(ULTItemInstance* ItemInstance, ELTEquipmentSlotType SlotType) const;

	/** 디버그 출력 */
	UFUNCTION(Exec)
	void PrintEquipment();

public:
	//~ 인벤토리 연동

	/** 인벤토리에서 아이템을 가져와 장착 */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool TryEquipFromInventory(ULTInventoryManagerComponent* Inventory, const FIntPoint& SlotPosition);

	/** 장비를 해제하고 인벤토리에 추가 */
	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool TryUnequipToInventory(ELTEquipmentSlotType SlotType, ULTInventoryManagerComponent* Inventory);

public:
	//~ Getters
	const TArray<FLTEquipmentEntry>& GetAllEntries() const { return EquipmentSlots; }

public:
	/** 장비 변경 델리게이트 */
	UPROPERTY(BlueprintAssignable, Category = "Equipment")
	FLTOnEquipmentChanged OnEquipmentChanged;

private:
	/** 장비 Actor 스폰 */
	AActor* SpawnEquipmentActor(ULTItemInstance* ItemInstance, const ULTItemFragment_Equippable* Fragment);

	/** 장비 Actor 제거 */
	void DestroyEquipmentActor(ELTEquipmentSlotType SlotType);

	/** AbilitySet 부여 */
	void GrantAbilitySet(ELTEquipmentSlotType SlotType, const ULAbilitySet* AbilitySet);

	/** AbilitySet 제거 */
	void RemoveAbilitySet(ELTEquipmentSlotType SlotType);

	/** AbilitySystemComponent 캐시 */
	ULAbilitySystemComponent* GetAbilitySystemComponent() const;

private:
	/** 장비 슬롯 배열 (ELTEquipmentSlotType::Count 크기) */
	UPROPERTY()
	TArray<FLTEquipmentEntry> EquipmentSlots;
};
