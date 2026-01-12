// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTElectricField.h"

#include "LTElectricFieldManagerComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameModes/LGameState.h"
#include "Kismet/GameplayStatics.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTElectricField)

ALTElectricField::ALTElectricField(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	// 네트워크 리플리케이션 설정
	bReplicates = true;
	bAlwaysRelevant = true;
	AActor::SetReplicateMovement(true);

	// 메시 컴포넌트 생성
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetIsReplicated(true);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetRootComponent(MeshComponent);
}

void ALTElectricField::BeginPlay()
{
	Super::BeginPlay();

	// GameState의 ElectricFieldManagerComponent에 자신을 등록
	if (ALGameState* GameState = Cast<ALGameState>(UGameplayStatics::GetGameState(this)))
	{
		if (ULTElectricFieldManagerComponent* ElectricFieldManager = GameState->FindComponentByClass<ULTElectricFieldManagerComponent>())
		{
			ElectricFieldManager->ElectricFieldActor = this;
		}
	}
}
