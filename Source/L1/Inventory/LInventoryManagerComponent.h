// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/ActorComponent.h"
#include "LInventoryManagerComponent.generated.h"

class ULInventoryItemDefinition;
class ULInventoryItemInstance;
class ULInventoryManagerComponent;
class UObject;

//Inventory Item 단위 객체
/** A single entry in an inventory */
USTRUCT(BlueprintType)
struct FLInventoryEntry
{
	GENERATED_BODY()

	FLInventoryEntry()
	{}

private:
	friend FLInventoryList;
	friend ULInventoryManagerComponent;

	UPROPERTY()
	TObjectPtr<ULInventoryItemInstance> Instance = nullptr;

	UPROPERTY()
	int32 StackCount = 0;

	UPROPERTY(NotReplicated)
	int32 LastObservedCount = INDEX_NONE;
};

//Inventory 관리 객체
/** List of inventory items */
USTRUCT(BlueprintType)
struct FLInventoryList
{
	GENERATED_BODY()
	
	FLInventoryList()
		: OwnerComponent(nullptr)
	{
	}

	FLInventoryList(UActorComponent* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}
public:
	ULInventoryItemInstance* AddEntry(TSubclassOf<ULInventoryItemDefinition> ItemClass, int32 StackCount);

private:
	friend ULInventoryManagerComponent;

private:
	// Replicated list of items
	UPROPERTY()
	TArray<FLInventoryEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComponent;
};

//컨트롤러에 부착하는데 왜 ActorComponent를 상속받는가?
UCLASS(BlueprintType)
class L1_API ULInventoryManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULInventoryManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	UFUNCTION(BlueprintCallable, Category = Inventory)
	ULInventoryItemInstance* AddItemDefinition(TSubclassOf<ULInventoryItemDefinition> ItemDef, int32 StackCount = 1);
private:
	UPROPERTY()
	FLInventoryList InventoryList;
};
