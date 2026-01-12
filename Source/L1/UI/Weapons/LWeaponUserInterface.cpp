// Copyright Epic Games, Inc. All Rights Reserved.

#include "LWeaponUserInterface.h"

#include "Equipment/LEquipmentManagerComponent.h"
#include "Weapons/LWeaponInstance.h"


ULWeaponUserInterface::ULWeaponUserInterface(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULWeaponUserInterface::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	//�� Tick���� ������?
	//Delegate �� �� �����ٵ�
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (APawn* Pawn = GetOwningPlayerPawn())
	{
		if (ULEquipmentManagerComponent* EquipmentManager = Pawn->FindComponentByClass<ULEquipmentManagerComponent>())
		{
			if (ULWeaponInstance* NewInstance = EquipmentManager->GetFirstInstanceOfType<ULWeaponInstance>())
			{
				if (NewInstance != CurrentInstance && IsValid(NewInstance->GetInstigator()))
				{
					ULWeaponInstance* OldWeapon = CurrentInstance;
					CurrentInstance = NewInstance;
					//BP�� Tick�� �� �����ٵ�
					OnWeaponChanged(OldWeapon, CurrentInstance);
				}
			}
		}
	}
}
