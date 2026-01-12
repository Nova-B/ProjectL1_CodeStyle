// Copyright Epic Games, Inc. All Rights Reserved.

#include "Actors/LHookRope.h"
#include "Component/LHookComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/KismetMathLibrary.h"

ALHookRope::ALHookRope()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
	SetRootComponent(SceneComponent);

	SplineMeshComponent = CreateDefaultSubobject<USplineMeshComponent>(TEXT("SplineMeshComponent"));
	SplineMeshComponent->SetupAttachment(RootComponent);
}

void ALHookRope::BeginPlay()
{
	Super::BeginPlay();

	ULHookComponent* HookComp = GetHookComponent();
	if (IsValid(HookComp))
	{
		HookComp->OnReleasedHook.AddDynamic(this, &ThisClass::HandleHookReleased);
	}
}

void ALHookRope::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

ULHookComponent* ALHookRope::GetHookComponent() const
{
	AActor* OwnerActor = GetOwner();
	if (!IsValid(OwnerActor))
	{
		return nullptr;
	}

	return OwnerActor->FindComponentByClass<ULHookComponent>();
}

void ALHookRope::SetRopeTransform(const FVector& StartLocation, const FVector& EndLocation)
{
	SetActorLocation(StartLocation);

	float Distance = FVector::Distance(StartLocation, EndLocation);

	SetActorScale3D(FVector(Distance / 100.f, 0.2f, 0.2f));

	FRotator NewRotation = UKismetMathLibrary::MakeRotFromX(EndLocation - StartLocation);
	SetActorRotation(NewRotation);
}

void ALHookRope::SetIsRight(bool bInIsRight)
{
	if (bIsRight != bInIsRight)
	{
		bIsRight = bInIsRight;
	}
}

void ALHookRope::HandleHookReleased(bool bInIsRight)
{
	bool bShouldDestroy = (bInIsRight && bIsRight) || (!bInIsRight && !bIsRight);
	if (bShouldDestroy)
	{
		Destroy();
	}
}
