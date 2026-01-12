// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/PawnComponent.h"
#include "AbilitySystem/LAbilitySet.h"

#include "LEquipmentManagerComponent.generated.h"

class UActorComponent;
class ULEquipmentDefinition;
class ULEquipmentInstance;
class ULEquipmentManagerComponent;
class ULAbilitySystemComponent;
class UObject;
struct FLEquipmentList;


/** A single piece of applied equipment */
USTRUCT(BlueprintType)
struct FLAppliedEquipmentEntry
{
	GENERATED_BODY()

	FLAppliedEquipmentEntry()
	{}

private:
	friend FLEquipmentList;
	friend ULEquipmentManagerComponent;

	// The equipment class that got equipped
	/** 장착물에 대한 메타 데이터 */
	UPROPERTY()
	TSubclassOf<ULEquipmentDefinition> EquipmentDefinition;

	/** Definition에 의해 생성된 인스턴스 */
	UPROPERTY()
	TObjectPtr<ULEquipmentInstance> Instance = nullptr;

	// Authority-only list of granted handles
	/** 무기에 할당된 GameAbility 관리 */
	UPROPERTY()
	FLAbilitySet_GrantedHandles GrantedHandles;
};


/** List of applied equipment */
/** 생성된 객체를 관리하는 List */
USTRUCT(BlueprintType)
struct FLEquipmentList
{
	GENERATED_BODY()

	FLEquipmentList()
		: OwnerComponent(nullptr)
	{
	}

	FLEquipmentList(UActorComponent* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}

public:
	ULEquipmentInstance* AddEntry(TSubclassOf<ULEquipmentDefinition> EquipmentDefinition);
	void RemoveEntry(ULEquipmentInstance* Instance);

private:

	ULAbilitySystemComponent* GetAbilitySystemComponent() const;

	friend ULEquipmentManagerComponent;

private:
	// Replicated list of equipment entries
	/** 장착물에 대한 리스트 */
	UPROPERTY()
	TArray<FLAppliedEquipmentEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComponent;
};

/**
 * 
 */
UCLASS()
class L1_API ULEquipmentManagerComponent : public UPawnComponent
{
	GENERATED_BODY()
public:
	ULEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	ULEquipmentInstance* EquipItem(TSubclassOf<ULEquipmentDefinition> EquipmentClass);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	void UnequipItem(ULEquipmentInstance* ItemInstance);

	/** Returns the first equipped instance of a given type, or nullptr if none are found */
	UFUNCTION(BlueprintCallable, BlueprintPure)
	ULEquipmentInstance* GetFirstInstanceOfType(TSubclassOf<ULEquipmentInstance> InstanceType);

	/** Returns all equipped instances of a given type, or an empty array if none are found */
	UFUNCTION(BlueprintCallable, BlueprintPure)
	TArray<ULEquipmentInstance*> GetEquipmentInstancesOfType(TSubclassOf<ULEquipmentInstance> InstanceType) const;

	template <typename T>
	T* GetFirstInstanceOfType()
	{
		return (T*)GetFirstInstanceOfType(T::StaticClass());
	}

private:
	UPROPERTY()
	FLEquipmentList EquipmentList;
};
