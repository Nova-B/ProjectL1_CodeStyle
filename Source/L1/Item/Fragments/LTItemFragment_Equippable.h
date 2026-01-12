// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Item/LTItemFragment.h"
#include "LTItemFragment_Equippable.generated.h"

class ULAbilitySet;

/**
 * ELTEquipmentSlotType
 * 장비 슬롯 타입 정의
 */
UENUM(BlueprintType)
enum class ELTEquipmentSlotType : uint8
{
	None,
	Head,
	Chest,
	Legs,
	Feet,
	Hands,
	MainWeapon,
	SubWeapon,
	Accessory1,
	Accessory2,
	Count UMETA(Hidden)
};

/**
 * ULTItemFragment_Equippable
 * 장착 가능한 아이템을 위한 Fragment
 * 아이템이 어떤 슬롯에 장착될 수 있는지, 장착 시 스폰할 Actor 정보를 정의
 */
UCLASS()
class L1_API ULTItemFragment_Equippable : public ULTItemFragment
{
	GENERATED_BODY()

public:
	ULTItemFragment_Equippable(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

public:
	/** 장착 가능한 슬롯 타입 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	ELTEquipmentSlotType SlotType = ELTEquipmentSlotType::None;

	/** 장착 시 스폰할 Actor 클래스 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	TSubclassOf<AActor> ActorToSpawn;

	/** Actor를 부착할 소켓 이름 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	FName AttachSocket;

	/** 소켓 기준 상대 Transform */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	FTransform AttachTransform;

	/** 장착 시 부여할 Ability Set */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	TObjectPtr<const ULAbilitySet> AbilitySetToGrant;
};
