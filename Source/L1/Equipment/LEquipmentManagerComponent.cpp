// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipment/LEquipmentManagerComponent.h"

#include "Engine/ActorChannel.h"
#include "LEquipmentDefinition.h"
#include "LEquipmentInstance.h"

#include "AbilitySystem/LAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"


ULEquipmentInstance* FLEquipmentList::AddEntry(TSubclassOf<ULEquipmentDefinition> EquipmentDefinition)
{
	ULEquipmentInstance* Result = nullptr;

	check(EquipmentDefinition != nullptr);
	check(OwnerComponent);
	check(OwnerComponent->GetOwner()->HasAuthority());

	const ULEquipmentDefinition* EquipmentCDO = GetDefault<ULEquipmentDefinition>(EquipmentDefinition);

	TSubclassOf<ULEquipmentInstance> InstanceType = EquipmentCDO->InstanceType;
	if (InstanceType == nullptr)
	{
		//차라리 Crash를 내는게 낫지 않나?
		InstanceType = ULEquipmentInstance::StaticClass();
	}

	FLAppliedEquipmentEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.EquipmentDefinition = EquipmentDefinition;
	NewEntry.Instance = NewObject<ULEquipmentInstance>(OwnerComponent->GetOwner(), InstanceType);  //@TODO: Using the actor instead of component as the outer due to UE-127172
	Result = NewEntry.Instance;

	if (ULAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		for (const TObjectPtr<const ULAbilitySet>& AbilitySet : EquipmentCDO->AbilitySetsToGrant)
		{
			//함수 내부에서 NewEntry.GrantedHandles에 GameAbility가 추가된다.
			AbilitySet->GiveToAbilitySystem(ASC, /*inout*/ &NewEntry.GrantedHandles, Result);
		}
	}

	Result->SpawnEquipmentActors(EquipmentCDO->ActorsToSpawn);

	return Result;
}

void FLEquipmentList::RemoveEntry(ULEquipmentInstance* Instance)
{
	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FLAppliedEquipmentEntry& Entry = *EntryIt;
		if (Entry.Instance == Instance)
		{
			if (ULAbilitySystemComponent* ASC = GetAbilitySystemComponent())
			{
				//관리하고 있는 Handle을 통해 GameAbility를 제거한다.
				Entry.GrantedHandles.TakeFromAbilitySystem(ASC);
			}

			Instance->DestroyEquipmentActors();

			EntryIt.RemoveCurrent();
		}
	}
}

ULAbilitySystemComponent* FLEquipmentList::GetAbilitySystemComponent() const
{
	check(OwnerComponent);
	AActor* OwningActor = OwnerComponent->GetOwner();
	//UAbilitySystemGlobals::GetAbilitySystemComponentFromActor 함수 설명
	//IAbilitySystemInterface을 상속받은 Actor의 GetAbilitySystemComponent를 호출한다
	return Cast<ULAbilitySystemComponent>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwningActor));
}

ULEquipmentManagerComponent::ULEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer), EquipmentList(this)
{
	bWantsInitializeComponent = true;
}

ULEquipmentInstance* ULEquipmentManagerComponent::EquipItem(TSubclassOf<ULEquipmentDefinition> EquipmentClass)
{
	ULEquipmentInstance* Result = nullptr;
	if (EquipmentClass)
	{
		Result = EquipmentList.AddEntry(EquipmentClass);
		if (Result)
		{
			Result->OnEquipped();
		}
	}
	return Result;
}

void ULEquipmentManagerComponent::UnequipItem(ULEquipmentInstance* ItemInstance)
{
	if (ItemInstance)
	{
		ItemInstance->OnUnequipped();
		EquipmentList.RemoveEntry(ItemInstance);
	}
}

ULEquipmentInstance* ULEquipmentManagerComponent::GetFirstInstanceOfType(TSubclassOf<ULEquipmentInstance> InstanceType)
{
	//맨 첫 번째 EquipmentInstance를 반환
	for (FLAppliedEquipmentEntry& Entry : EquipmentList.Entries)
	{
		if (ULEquipmentInstance* Instance = Entry.Instance)
		{
			if (Instance->IsA(InstanceType))
			{
				return Instance;
			}
		}
	}

	return nullptr;
}

TArray<ULEquipmentInstance*> ULEquipmentManagerComponent::GetEquipmentInstancesOfType(TSubclassOf<ULEquipmentInstance> InstanceType) const
{
	TArray<ULEquipmentInstance*> Results;
	for (const FLAppliedEquipmentEntry& Entry : EquipmentList.Entries)
	{
		if (ULEquipmentInstance* Instance = Entry.Instance)
		{
			if (Instance->IsA(InstanceType))
			{
				Results.Add(Instance);
			}
		}
	}
	return Results;
}
