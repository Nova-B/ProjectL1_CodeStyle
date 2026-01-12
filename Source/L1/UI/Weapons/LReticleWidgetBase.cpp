// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Weapons/LReticleWidgetBase.h"
#include "Inventory/LInventoryItemInstance.h"
#include "Weapons/LWeaponInstance.h"

ULReticleWidgetBase::ULReticleWidgetBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULReticleWidgetBase::InitializeFromWeapon(ULWeaponInstance* InWeapon)
{
	WeaponInstance = InWeapon;
	InventoryInstance = nullptr;
	if (IsValid(WeaponInstance))
	{
		InventoryInstance = Cast<ULInventoryItemInstance>(WeaponInstance->GetInstigator());
	}
	OnWeaponInitialized();
}
