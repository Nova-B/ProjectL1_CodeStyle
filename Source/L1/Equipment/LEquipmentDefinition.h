// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Templates/SubclassOf.h"

#include "LEquipmentDefinition.generated.h"

class AActor;
class ULEquipmentInstance;
class ULAbilitySet;

USTRUCT()
struct FLEquipmentActorToSpawn
{
	GENERATED_BODY()

	FLEquipmentActorToSpawn()
	{}

	/** 스폰할 액터 클래스 */
	UPROPERTY(EditAnywhere, Category = Equipment)
	TSubclassOf<AActor> ActorToSpawn;

	/** 부착할 bone socket */
	UPROPERTY(EditAnywhere, Category = Equipment)
	FName AttachSocket;

	/** socket에서 부착할 추가적인 Relative Transform */
	UPROPERTY(EditAnywhere, Category = Equipment)
	FTransform AttachTransform;
};

/**
 * ULEquipmentDefinition
 *
 * Definition of a piece of equipment that can be applied to a pawn
 * 장착아이템에 대한 정의 클래스(메타 데이터)
 */
UCLASS(Blueprintable)
class L1_API ULEquipmentDefinition : public UObject
{
	GENERATED_BODY()
public:
	ULEquipmentDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// Class to spawn
	/** 해당 메타 데이터를 사용해, 어떤 인스턴스를 스폰할지 결정하는 클래스 */
	UPROPERTY(EditDefaultsOnly, Category = Equipment)
	TSubclassOf<ULEquipmentInstance> InstanceType;

	// Actors to spawn on the pawn when this is equipped
	/** 해당 장착 아이템을 사요하면 어떤 Actor가 스폰이 되는지에 대한 정보를 담고 있다 */
	UPROPERTY(EditDefaultsOnly, Category = Equipment)
	TArray<FLEquipmentActorToSpawn> ActorsToSpawn;

	// Gameplay ability sets to grant when this is equipped
	/** 장착된 무기에 따라 부여되는 Ability Set */
	UPROPERTY(EditDefaultsOnly, Category = Equipment)
	TArray<TObjectPtr<const ULAbilitySet>> AbilitySetsToGrant;
};
