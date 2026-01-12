// Copyright Epic Games, Inc. All Rights Reserved.

#include "Component/LHookComponent.h"
#include "Character/LTitanCharacter.h"
#include "Actors/LHookActor.h"
#include "CableComponent.h"
#include "Camera/CameraComponent.h"
#include "Camera/LCameraComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

FName ULHookComponent::LeftHookSocketName(TEXT("hook_l"));
FName ULHookComponent::RightHookSocketName(TEXT("hook_r"));

namespace
{
	constexpr float SmartAimTraceRadius = 250.f;
	constexpr float SmartAimPhase2StartOffset = 2500.f;
	constexpr float SmartAimPhase3StartOffset = 5500.f;
	constexpr int32 SmartAimPhaseCount = 3;
}

ULHookComponent::ULHookComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void ULHookComponent::BeginPlay()
{
	Super::BeginPlay();

	OnReceiveHookLocation.AddDynamic(this, &ThisClass::HandleReceiveHookLocation);
}

void ULHookComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	CalculateSmartAimLocation();
	CheckHookBlockPoint();
}

ALTitanCharacter* ULHookComponent::GetOwnerCharacter()
{
	if (CachedOwnerCharacter.IsValid())
	{
		return CachedOwnerCharacter.Get();
	}

	CachedOwnerCharacter = Cast<ALTitanCharacter>(GetOwner());
	return CachedOwnerCharacter.Get();
}

bool ULHookComponent::GetCurrentHookAttractionLocation(FVector& OutAttractionLocation) const
{
	bool bHasHookPoint = false;

	if (bIsLeftHookAttached && bIsRightHookAttached)
	{
		FVector LeftLocation;
		FVector RightLocation;
		bHasHookPoint = GetHookLocationOrBlockPoint(false, LeftLocation)
			&& GetHookLocationOrBlockPoint(true, RightLocation);

		OutAttractionLocation = (LeftLocation + RightLocation) * 0.5f;
	}
	else if (bIsLeftHookAttached)
	{
		bHasHookPoint = GetHookLocationOrBlockPoint(false, OutAttractionLocation);
	}
	else if (bIsRightHookAttached)
	{
		bHasHookPoint = GetHookLocationOrBlockPoint(true, OutAttractionLocation);
	}

	return bHasHookPoint;
}

bool ULHookComponent::GetHookLocationOrBlockPoint(bool bIsRight, FVector& OutLocation) const
{
	bool bHasHookPoint = false;

	if (bIsRight)
	{
		if (RightHookPoints.Num() > 0)
		{
			OutLocation = RightHookPoints.Last();
			bHasHookPoint = true;
		}
	}
	else
	{
		if (LeftHookPoints.Num() > 0)
		{
			OutLocation = LeftHookPoints.Last();
			bHasHookPoint = true;
		}
	}

	return bHasHookPoint;
}

void ULHookComponent::HandleReceiveHookLocation(bool bIsRight, const FVector& HookLocation, const FVector& AttractionLocation)
{
	const bool bCanAddHookPoint = (bIsRight && !bIsRightHookAttached && bWantRightHook)
		|| (!bIsRight && !bIsLeftHookAttached && bWantLeftHook);

	if (bCanAddHookPoint)
	{
		AddHookPoint(bIsRight, HookLocation, AttractionLocation);
	}
}

void ULHookComponent::AddHookPoint(bool bIsRight, const FVector& HookLocation, const FVector& AttractionLocation)
{
	if (bIsRight)
	{
		RightHookPoints.Add(HookLocation);
		RightHookPointNormals.Add(AttractionLocation);
		RightHookEdgeTangent.Add(FVector::ZeroVector);
		bIsRightHookAttached = true;
	}
	else
	{
		LeftHookPoints.Add(HookLocation);
		LeftHookPointNormals.Add(AttractionLocation);
		LeftHookEdgeTangent.Add(FVector::ZeroVector);
		bIsLeftHookAttached = true;
	}

	SetCableCompVisibility(bIsRight, false);
	OnBeginHooked.Broadcast();
}

void ULHookComponent::FireHook(bool bIsRight)
{
	ALTitanCharacter* OwnerCharacter = GetOwnerCharacter();
	if (!OwnerCharacter)
	{
		UE_LOG(LogTemp, Error, TEXT("ULHookComponent::FireHook - Owner character is invalid"));
		return;
	}

	// Get camera for aim direction
	APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(this, 0);
	if (!CameraManager)
	{
		UE_LOG(LogTemp, Error, TEXT("ULHookComponent::FireHook - Camera manager is invalid"));
		return;
	}

	const bool bCanFire = bIsRight ? !IsValid(RightHookActor) : !IsValid(LeftHookActor);
	if (!bCanFire)
	{
		return;
	}

	FVector StartLocation = CameraManager->GetCameraLocation();
	FVector EndLocation = StartLocation + (CameraManager->GetCameraRotation().Vector() * HookTraceLength);

	// Apply smart aim if active
	if (bIsRight)
	{
		if (IsFoundRightSmartAim())
		{
			EndLocation = GetRightSmartAimLocation();
		}
	}
	else
	{
		if (IsFoundLeftSmartAim())
		{
			EndLocation = GetLeftSmartAimLocation();
		}
	}

	// Line trace to find hook point
	FHitResult HitResult;
	TArray<AActor*> IgnoreActors;
	IgnoreActors.Add(GetOwner());

	UKismetSystemLibrary::LineTraceSingle(
		this,
		StartLocation,
		EndLocation,
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
		false,
		IgnoreActors,
		EDrawDebugTrace::None,
		HitResult,
		true,
		FLinearColor::Red,
		FLinearColor::Green,
		1.0f
	);

	if (!HookActorClass)
	{
		UE_LOG(LogTemp, Error, TEXT("ULHookComponent::FireHook - HookActorClass is not set"));
		return;
	}

	FVector HitLocation = HitResult.bBlockingHit ? HitResult.ImpactPoint : EndLocation;
	FVector SpawnLocation = bIsRight
		? OwnerCharacter->GetMesh()->GetSocketLocation(RightHookSocketName)
		: OwnerCharacter->GetMesh()->GetSocketLocation(LeftHookSocketName);
	FRotator HitRotation = UKismetMathLibrary::FindLookAtRotation(OwnerCharacter->GetActorLocation(), HitLocation);

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerCharacter;

	ALHookActor* HookActor = GetWorld()->SpawnActor<ALHookActor>(
		HookActorClass,
		SpawnLocation,
		HitRotation,
		SpawnParams
	);

	if (bIsRight)
	{
		RightHookActor = HookActor;
		bWantRightHook = true;
	}
	else
	{
		LeftHookActor = HookActor;
		bWantLeftHook = true;
	}

	HookActor->Initialize(bIsRight);
	HookActor->OnHookReturnFinishDelegate.AddUniqueDynamic(this, &ThisClass::OnEndReleaseHook);

	SetCableCompVisibility(bIsRight, true);
}

void ULHookComponent::StartReleaseHook(bool bIsRight)
{
	ALHookActor* HookActor = bIsRight ? RightHookActor : LeftHookActor;

	if (!IsValid(HookActor))
	{
		return;
	}

	if (bIsRight)
	{
		bWantRightHook = false;
		RightHookPoints.Empty();
		RightHookPointNormals.Empty();
		bIsRightHookAttached = false;
	}
	else
	{
		bWantLeftHook = false;
		LeftHookPoints.Empty();
		LeftHookPointNormals.Empty();
		bIsLeftHookAttached = false;
	}

	SetCableCompVisibility(bIsRight, true);
	HookActor->OnReleaseHook();
	OnReleasedHook.Broadcast(bIsRight);

	if (!bIsRightHookAttached && !bIsLeftHookAttached)
	{
		OnNoLongerHooked.Broadcast();
	}
	else
	{
		OnBeginHooked.Broadcast();
	}
}

void ULHookComponent::OnEndReleaseHook(bool bIsRight)
{
	SetCableCompVisibility(bIsRight, false);
	ALHookActor* HookActor = bIsRight ? RightHookActor : LeftHookActor;

	if (IsValid(HookActor))
	{
		HookActor->OnHookReturnFinishDelegate.RemoveDynamic(this, &ThisClass::OnEndReleaseHook);
		HookActor->Destroy();
	}

	if (bIsRight)
	{
		RightHookActor = nullptr;
	}
	else
	{
		LeftHookActor = nullptr;
	}
}

void ULHookComponent::SetCableCompVisibility(bool bIsRight, bool bIsVisible)
{
	ALTitanCharacter* OwnerCharacter = GetOwnerCharacter();
	if (!OwnerCharacter)
	{
		UE_LOG(LogTemp, Error, TEXT("ULHookComponent::SetCableCompVisibility - Owner character is invalid"));
		return;
	}

	UCableComponent* CableComp = bIsRight
		? OwnerCharacter->GetRightCableComponent()
		: OwnerCharacter->GetLeftCableComponent();

	if (!IsValid(CableComp))
	{
		UE_LOG(LogTemp, Error, TEXT("ULHookComponent::SetCableCompVisibility - CableComp is invalid"));
		return;
	}

	CableComp->SetVisibility(bIsVisible);

	if (bIsVisible)
	{
		ALHookActor* HookActor = bIsRight ? RightHookActor : LeftHookActor;
		if (!IsValid(HookActor))
		{
			UE_LOG(LogTemp, Error, TEXT("ULHookComponent::SetCableCompVisibility - HookActor is invalid"));
			return;
		}
		CableComp->SetAttachEndToComponent(HookActor->GetRootComponent());
	}
}

bool ULHookComponent::GetHookLocation(FVector& OutHookLocation) const
{
	if (IsValid(RightHookActor))
	{
		OutHookLocation = RightHookActor->GetActorLocation();
		return true;
	}
	else if (IsValid(LeftHookActor))
	{
		OutHookLocation = LeftHookActor->GetActorLocation();
		return true;
	}

	return false;
}

void ULHookComponent::SetSmartAiming(bool bEnable)
{
	bIsSmartAiming = bEnable;
}

bool ULHookComponent::TrySmartAimTrace(const FVector& SocketLocation, const FRotator& SmartAimRotation, FVector& OutHitLocation)
{
	ALTitanCharacter* OwnerCharacter = GetOwnerCharacter();
	if (!OwnerCharacter)
	{
		return false;
	}

	const FRotator BaseAimRotation = OwnerCharacter->GetBaseAimRotation();

	for (int32 Phase = 1; Phase <= SmartAimPhaseCount; Phase++)
	{
		const FRotator CombinedRotation = UKismetMathLibrary::ComposeRotators(BaseAimRotation, SmartAimRotation * Phase);
		const FVector TraceDirection = CombinedRotation.Vector();

		FVector StartLocation;
		FVector EndLocation;
		FHitResult HitResult;

		if (Phase == 1)
		{
			// Phase 1: Line trace from socket
			StartLocation = SocketLocation;
			EndLocation = StartLocation + (TraceDirection * HookTraceLength);

			UKismetSystemLibrary::LineTraceSingle(
				this,
				StartLocation,
				EndLocation,
				UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
				false,
				TArray<AActor*>(),
				EDrawDebugTrace::None,
				HitResult,
				true
			);
		}
		else
		{
			// Phase 2, 3: Sphere trace from offset
			const float StartOffset = (Phase == 2) ? SmartAimPhase2StartOffset : SmartAimPhase3StartOffset;

			StartLocation = SocketLocation + TraceDirection * StartOffset;
			EndLocation = SocketLocation + TraceDirection * (HookTraceLength - SmartAimTraceRadius);

			UKismetSystemLibrary::SphereTraceSingle(
				this,
				StartLocation,
				EndLocation,
				SmartAimTraceRadius,
				UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
				false,
				TArray<AActor*>(),
				EDrawDebugTrace::None,
				HitResult,
				true
			);
		}

		if (HitResult.bBlockingHit)
		{
			OutHitLocation = HitResult.ImpactPoint;
			return true;
		}
	}

	return false;
}

void ULHookComponent::CalculateSmartAimLocation()
{
	if (!bIsSmartAiming)
	{
		return;
	}

	ALTitanCharacter* OwnerCharacter = GetOwnerCharacter();
	if (!OwnerCharacter)
	{
		return;
	}

	const FVector LeftHookSocketLocation = OwnerCharacter->GetMesh()->GetSocketLocation(LeftHookSocketName);
	const FVector RightHookSocketLocation = OwnerCharacter->GetMesh()->GetSocketLocation(RightHookSocketName);

	bIsFoundLeftSmartAim = TrySmartAimTrace(LeftHookSocketLocation, LeftSmartAimRotation, LeftSmartAimLocation);
	bIsFoundRightSmartAim = TrySmartAimTrace(RightHookSocketLocation, RightSmartAimRotation, RightSmartAimLocation);
}

void ULHookComponent::CheckHookBlockPoint()
{
	CheckHookBlockPointForSide(true);
	CheckHookBlockPointForSide(false);
}

void ULHookComponent::CheckHookBlockPointForSide(bool bIsRight)
{
	const FName& SocketName = bIsRight ? RightHookSocketName : LeftHookSocketName;
	const bool bIsHookAttached = bIsRight ? bIsRightHookAttached : bIsLeftHookAttached;

	if (bIsHookAttached)
	{
		ProcessBlockPointDetection(bIsRight, SocketName);
	}
	TryRemoveObsoleteBlockPoint(bIsRight, SocketName);
}

void ULHookComponent::TryRemoveObsoleteBlockPoint(bool bIsRight, const FName& SocketName)
{
	const TArray<FVector>& HookPoints = bIsRight ? RightHookPoints : LeftHookPoints;

	int32 PointCount = HookPoints.Num();
	if (PointCount < 2)
	{
		return;
	}

	ALTitanCharacter* OwnerCharacter = GetOwnerCharacter();
	if (!OwnerCharacter)
	{
		return;
	}

	FVector SocketLocation = OwnerCharacter->GetMesh()->GetSocketLocation(SocketName);
	FVector LastPoint = HookPoints[PointCount - 2];
	FHitResult HitResult;

	UKismetSystemLibrary::LineTraceSingle(
		OwnerCharacter,
		SocketLocation,
		LastPoint,
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::None,
		HitResult,
		true,
		FLinearColor::Red,
		FLinearColor::Green,
		0.1f
	);

	if (!HitResult.bBlockingHit)
	{
		RemoveLastBlockPoint(bIsRight);
	}
}

void ULHookComponent::ProcessBlockPointDetection(bool bIsRight, const FName& SocketName)
{
	ALTitanCharacter* OwnerCharacter = GetOwnerCharacter();
	if (!OwnerCharacter)
	{
		return;
	}

	FVector HookLocation;
	if (!GetHookLocationOrBlockPoint(bIsRight, HookLocation))
	{
		return;
	}

	FVector SocketLocation = OwnerCharacter->GetMesh()->GetSocketLocation(SocketName);
	FHitResult HitResult1;

	UKismetSystemLibrary::LineTraceSingle(
		OwnerCharacter,
		SocketLocation,
		UKismetMathLibrary::VLerp(SocketLocation, HookLocation, 0.99f),
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::None,
		HitResult1,
		true
	);

	if (!HitResult1.bBlockingHit)
	{
		return;
	}

	FHitResult HitResult2;
	UKismetSystemLibrary::LineTraceSingle(
		OwnerCharacter,
		HookLocation,
		SocketLocation,
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::ForDuration,
		HitResult2,
		true,
		FLinearColor::Yellow,
		FLinearColor::Blue,
		0.1f
	);

	FVector BlockNormal = UKismetMathLibrary::VLerp(HitResult1.ImpactNormal, HitResult2.ImpactNormal, 0.5f).GetSafeNormal();
	FVector EdgeTangent = HitResult1.ImpactNormal.Cross(HitResult2.ImpactNormal);

	const TArray<FVector>& HookPointNormals = bIsRight ? RightHookPointNormals : LeftHookPointNormals;
	FVector BlockLocation = HitResult1.ImpactPoint + UKismetMathLibrary::VLerp(HitResult1.ImpactNormal, HookPointNormals.Last(), 0.5f) * HookRopeWallDistance;

	AddBlockPointInfo(bIsRight, BlockLocation, BlockNormal, EdgeTangent);
}

void ULHookComponent::AddBlockPointInfo(bool bIsRight, const FVector& BlockLocation, const FVector& BlockNormal, const FVector& EdgeTangent)
{
	if (bIsRight)
	{
		RightHookPoints.AddUnique(BlockLocation);
		RightHookPointNormals.Add(BlockNormal);
		RightHookEdgeTangent.Add(EdgeTangent);
	}
	else
	{
		LeftHookPoints.AddUnique(BlockLocation);
		LeftHookPointNormals.Add(BlockNormal);
		LeftHookEdgeTangent.Add(EdgeTangent);
	}

	OnHookBlockPointFound.Broadcast(bIsRight, BlockLocation, BlockNormal);
}

void ULHookComponent::AddBlockPoint(bool bIsRight, const FVector& BlockLocation)
{
	if (bIsRight)
	{
		RightHookPoints.AddUnique(BlockLocation);
	}
	else
	{
		LeftHookPoints.AddUnique(BlockLocation);
	}
}

void ULHookComponent::RemoveLastBlockPoint(bool bIsRight)
{
	if (bIsRight)
	{
		if (RightHookPoints.Num() > 0)
		{
			RightHookPoints.Pop();
			RightHookPointNormals.Pop();
			RightHookEdgeTangent.Pop();
		}
	}
	else
	{
		if (LeftHookPoints.Num() > 0)
		{
			LeftHookPoints.Pop();
			LeftHookPointNormals.Pop();
			LeftHookEdgeTangent.Pop();
		}
	}

	OnHookBlockPointRemoved.Broadcast(bIsRight);
}
