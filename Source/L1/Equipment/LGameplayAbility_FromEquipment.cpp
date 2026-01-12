// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipment/LGameplayAbility_FromEquipment.h"
#include "LEquipmentInstance.h"
#include "Inventory/LInventoryItemInstance.h"

ULGameplayAbility_FromEquipment::ULGameplayAbility_FromEquipment(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

ULEquipmentInstance* ULGameplayAbility_FromEquipment::GetAssociatedEquipment() const
{
	if (FGameplayAbilitySpec* Spec = UGameplayAbility::GetCurrentAbilitySpec())
	{
		//AbilityComponent의 FLEquipmentList::AddEntry에서 추가될 때 
		//GiveAbility에 ULEquipmentInstance를 SourceObject로 지정해서 넣어주기 때문에
		//ULEquipmentInstance로 가져올 수 있다.
		return Cast<ULEquipmentInstance>(Spec->SourceObject.Get());
	}

	return nullptr;
}

ULInventoryItemInstance* ULGameplayAbility_FromEquipment::GetAssociatedItem() const
{
	//Inventory Definition -> Inventory Item Instance -> Equipment Definition -> Equipment Instance 의 구조
	if (ULEquipmentInstance* Equipment = GetAssociatedEquipment())
	{
		//Ability Cost에서 무기를 가져오고 그곳에 저장되어 있는 GameplayStack에 대한 정보를 알아오기 위해
		//Inventory Instance가 필요
		return Cast<ULInventoryItemInstance>(Equipment->GetInstigator());
	}
	return nullptr;
}
