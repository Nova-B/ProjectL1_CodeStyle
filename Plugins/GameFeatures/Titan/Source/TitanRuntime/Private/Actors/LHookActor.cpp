// Copyright Epic Games, Inc. All Rights Reserved.

#include "Actors/LHookActor.h"
#include "Actors/LHookRope.h"
#include "Component/LHookComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Character.h"

ALHookActor::ALHookActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SetRootComponent(SphereComponent);

	SphereComponent->SetGenerateOverlapEvents(true);
	SphereComponent->SetCollisionResponseToAllChannels(ECR_Overlap);
	SphereComponent->SetCollisionObjectType(ECC_GameTraceChannel2);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->InitialSpeed = 25000.0f;
	ProjectileMovementComponent->MaxSpeed = 25000.0f;
	ProjectileMovementComponent->ProjectileGravityScale = 0.f;

	PrimaryActorTick.bCanEverTick = true;
}

void ALHookActor::BeginPlay()
{
	Super::BeginPlay();

	BindEvents();
	BindTimelineFunctions();
}

void ALHookActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ReturnTimeline.TickTimeline(DeltaTime);
	UpdateRope();
}

void ALHookActor::OnReleaseHook()
{
	if (bIsReturning)
	{
		return;
	}

	bIsReturning = true;

	GetWorldTimerManager().ClearTimer(HookTimeoutTimerHandle);

	ProjectileMovementComponent->SetActive(false);
	PrimaryActorTick.bStartWithTickEnabled = true;

	ReleaseStartLocation = GetActorLocation();

	ReturnTimeline.PlayFromStart();
}

void ALHookActor::Initialize(bool bIsRight)
{
	bIsRightHook = bIsRight;

	GetWorldTimerManager().SetTimer(
		HookTimeoutTimerHandle,
		this,
		&ThisClass::CheckHookTimeout,
		HookTimeoutDuration,
		false
	);
}

void ALHookActor::CheckHookTimeout()
{
	if (!bIsFoundHookPoint && !bIsReturning)
	{
		OnReleaseHook();
	}
}

void ALHookActor::OnSphereComponentBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == GetOwner() || OtherActor->IsA<ALHookActor>())
	{
		return;
	}

	//log OtherActor.name
	UE_LOG(LogTemp, Error, TEXT("ALHookActor::OnSphereComponentBeginOverlap %s"), *OtherActor->GetName());


	ULHookComponent* HookComp = GetHookComponent();
	if (!IsValid(HookComp))
	{
		UE_LOG(LogTemp, Error, TEXT("ALHookActor::OnSphereComponentBeginOverlap - HookComponent is invalid"));
		return;
	}

	if (SweepResult.ImpactPoint.IsZero())
	{
		return;
	}

	FVector NewLocation = SweepResult.ImpactPoint + SweepResult.ImpactNormal * ULHookComponent::HookRopeWallDistance - GetActorForwardVector() * 25.f;

	SetActorLocation(NewLocation);

	bIsFoundHookPoint = true;

	HookComp->OnReceiveHookLocation.Broadcast(bIsRightHook, NewLocation, SweepResult.ImpactNormal);

	ProjectileMovementComponent->StopMovementImmediately();

	SpawnRopeActor();
}

void ALHookActor::SpawnRopeActor()
{
	if (IsValid(RopeClass))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = GetOwner();
		SpawnParams.Instigator = GetInstigator();
		FTransform SpawnTransform;
		ALHookRope* NewRope = GetWorld()->SpawnActorDeferred<ALHookRope>(RopeClass, SpawnTransform, GetOwner(), GetInstigator());
		NewRope->SetIsRight(bIsRightHook);

		NewRope->FinishSpawning(SpawnTransform);
		RopeParts.AddUnique(NewRope);
	}
}

void ALHookActor::HandleReturnProgress(float Value)
{
	FVector NewLocation = FMath::Lerp(ReleaseStartLocation, GetOwner()->GetActorLocation(), Value);

	SetActorLocation(NewLocation);

	if (FMath::IsNearlyEqual(Value, 1.0f, 0.01f))
	{
		OnHookReturnFinishDelegate.Broadcast(bIsRightHook);
	}
}

ULHookComponent* ALHookActor::GetHookComponent()
{
	if (CachedHookComponent.IsValid())
	{
		return CachedHookComponent.Get();
	}

	AActor* OwnerActor = GetOwner();
	if (!IsValid(OwnerActor))
	{
		return nullptr;
	}

	CachedHookComponent = OwnerActor->FindComponentByClass<ULHookComponent>();
	return CachedHookComponent.Get();
}

ACharacter* ALHookActor::GetOwnerCharacter()
{
	if (CachedOwnerCharacter.IsValid())
	{
		return CachedOwnerCharacter.Get();
	}

	CachedOwnerCharacter = Cast<ACharacter>(GetOwner());
	return CachedOwnerCharacter.Get();
}

void ALHookActor::BindTimelineFunctions()
{
	if (IsValid(ReturnCurve))
	{
		FOnTimelineFloat ReturnProgress;
		ReturnProgress.BindUFunction(this, FName("HandleReturnProgress"));
		ReturnTimeline.AddInterpFloat(ReturnCurve, ReturnProgress);
	}
}

void ALHookActor::BindEvents()
{
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnSphereComponentBeginOverlap);

	ULHookComponent* HookComp = GetHookComponent();
	if (HookComp)
	{
		HookComp->OnHookBlockPointFound.AddDynamic(this, &ThisClass::HandleNewBlockPoint);
		HookComp->OnHookBlockPointRemoved.AddDynamic(this, &ThisClass::HandleBlockPointRemoved);
	}
}

void ALHookActor::HandleNewBlockPoint(bool bInIsRight, const FVector& InLocation, const FVector& InNormal)
{
	SpawnRopeActor();
	UpdateRope();
}

void ALHookActor::HandleBlockPointRemoved(bool bInIsRight)
{
	int32 LastIndex = RopeParts.Num() - 1;

	if (RopeParts.IsValidIndex(LastIndex) && IsValid(RopeParts[LastIndex]))
	{
		RopeParts[LastIndex]->Destroy();
		RopeParts.RemoveAt(LastIndex);
	}
}

void ALHookActor::UpdateRope()
{
	ACharacter* OwnerChar = GetOwnerCharacter();
	if (!IsValid(OwnerChar))
	{
		return;
	}

	ULHookComponent* HookComp = GetHookComponent();
	if (!IsValid(HookComp))
	{
		return;
	}

	FVector AttachLocation = bIsRightHook
		? OwnerChar->GetMesh()->GetSocketLocation(ULHookComponent::RightHookSocketName)
		: OwnerChar->GetMesh()->GetSocketLocation(ULHookComponent::LeftHookSocketName);

	TArray<FVector> TempLocations = bIsRightHook
		? HookComp->GetRightHookPoints()
		: HookComp->GetLeftHookPoints();

	TempLocations.Add(AttachLocation);

	for (int32 i = 0; i <= TempLocations.Num() - 2; i++)
	{
		if (RopeParts.IsValidIndex(i))
		{
			RopeParts[i]->SetRopeTransform(TempLocations[i + 1], TempLocations[i]);
		}
	}
}

bool ALHookActor::CanFire() const
{
	return true;
}
