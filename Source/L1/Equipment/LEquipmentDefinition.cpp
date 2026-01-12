// Fill out your copyright notice in the Description page of Project Settings.


#include "LEquipmentDefinition.h"
#include "LEquipmentInstance.h"

ULEquipmentDefinition::ULEquipmentDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	//기본값으로 InstanceType을 설정
	InstanceType = ULEquipmentInstance::StaticClass();
}
