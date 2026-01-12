// Copyright Epic Games, Inc. All Rights Reserved.

#include "Component/LTitanMovementComponent.h"
#include "Component/LHookComponent.h"
#include "Kismet/KismetMathLibrary.h"

ULTitanMovementComponent::ULTitanMovementComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTitanMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	BindTimelineFunctions();
	BindEvents();
}

void ULTitanMovementComponent::BindEvents()
{
	ULHookComponent* HookComp = GetHookComponent();
	if (HookComp)
	{
		HookComp->OnBeginHooked.AddDynamic(this, &ThisClass::OnBeginHooked);
		HookComp->OnNoLongerHooked.AddDynamic(this, &ThisClass::OnNoLongerHooked);
	}
}

void ULTitanMovementComponent::BindTimelineFunctions()
{
	if (IsValid(BoostFadeInCurve))
	{
		FOnTimelineFloat FadeInProgress;
		FadeInProgress.BindUFunction(this, FName("HandleBoostFadeInProgress"));
		BoostFadeInTimeline.AddInterpFloat(BoostFadeInCurve, FadeInProgress);
	}

	if (IsValid(BoostFadeOutCurve))
	{
		FOnTimelineFloat FadeOutProgress;
		FadeOutProgress.BindUFunction(this, FName("HandleBoostFadeOutProgress"));
		BoostFadeOutTimeline.AddInterpFloat(BoostFadeOutCurve, FadeOutProgress);
	}

	if (IsValid(RotationFadeCurve))
	{
		FOnTimelineFloat RotationFadeProgress;
		RotationFadeProgress.BindUFunction(this, FName("HandleRotationFadeProgress"));
		RotationFadeTimeline.AddInterpFloat(RotationFadeCurve, RotationFadeProgress);
	}

	if (IsValid(EndBoostFadeCurve))
	{
		FOnTimelineFloat EndBoostFadeProgress;
		EndBoostFadeProgress.BindUFunction(this, FName("HandleEndBoostFadeProgress"));
		EndBoostFadeTimeline.AddInterpFloat(EndBoostFadeCurve, EndBoostFadeProgress);
	}

	if (IsValid(SwingFadeInCurve))
	{
		FOnTimelineFloat SwingFadeInProgress;
		SwingFadeInProgress.BindUFunction(this, FName("HandleSwingFadeInProgress"));
		SwingFadeInTimeline.AddInterpFloat(SwingFadeInCurve, SwingFadeInProgress);
	}
}

ULHookComponent* ULTitanMovementComponent::GetHookComponent()
{
	if (CachedHookComponent.IsValid())
	{
		return CachedHookComponent.Get();
	}

	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return nullptr;
	}

	CachedHookComponent = Owner->FindComponentByClass<ULHookComponent>();
	return CachedHookComponent.Get();
}

void ULTitanMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateBoostForce();
	UpdateRotationDuringHooked(DeltaTime);

	BoostFadeInTimeline.TickTimeline(DeltaTime);
	BoostFadeOutTimeline.TickTimeline(DeltaTime);
	EndBoostFadeTimeline.TickTimeline(DeltaTime);
	RotationFadeTimeline.TickTimeline(DeltaTime);
	SwingFadeInTimeline.TickTimeline(DeltaTime);
}

void ULTitanMovementComponent::UpdateRotationDuringHooked(float InDeltaTime)
{
	ULHookComponent* HookComp = GetHookComponent();
	if (!IsValid(HookComp))
	{
		return;
	}

	if (!HookComp->IsRightHookAttached() && !HookComp->IsLeftHookAttached())
	{
		return;
	}

	FVector AttractionLocation;
	if (!HookComp->GetCurrentHookAttractionLocation(AttractionLocation))
	{
		return;
	}

	FVector VelocityDirection2D = Velocity.GetSafeNormal2D();
	const FRotator LookAtDirection = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), AttractionLocation);

	// Swing direction: -1 (left) ~ 0 (forward) ~ +1 (right)
	float VelocityDotHookLookDirection = VelocityDirection2D.Dot(UKismetMathLibrary::GetRightVector(LookAtDirection));

	// Character tilt during swing (Roll)
	FRotator SwingTiltRotation = FRotator::ZeroRotator;
	if (!IsMovingOnGround())
	{
		// More dramatic tilt when boosting (75 vs 35 degrees)
		const float Angle = IsBoosting() ? MaxSidewayCharacterAngleBoosting : MaxSidewayCharacterAngle;
		const float PitchAngle = UKismetMathLibrary::MapRangeClamped(VelocityDotHookLookDirection, -1.f, 1.f, -Angle, Angle);

		// Rotation around forward axis for sideways tilt
		SwingTiltRotation = UKismetMathLibrary::RotatorFromAxisAndAngle(GetOwner()->GetActorForwardVector(), PitchAngle);
	}

	// Yaw facing between velocity and hook direction
	FRotator FacingYawRotation = FRotator::ZeroRotator;
	FacingYawRotation.Yaw = UKismetMathLibrary::RLerp(UKismetMathLibrary::MakeRotFromX(Velocity), LookAtDirection, 0.5f, true).Yaw;

	// Compose Yaw and Roll with smooth interpolation
	FRotator TargetRotation = UKismetMathLibrary::RInterpTo(GetOwner()->GetActorRotation(), UKismetMathLibrary::ComposeRotators(FacingYawRotation, SwingTiltRotation), InDeltaTime, 4.f);

	GetOwner()->SetActorRotation(TargetRotation);
}

void ULTitanMovementComponent::OnBeginHooked()
{
	bOrientRotationToMovement = false;
}

void ULTitanMovementComponent::OnNoLongerHooked()
{
	RotationFadeTimeline.PlayFromStart();

	BoostFadeInTimeline.Stop();
	bIsBoostFade = false;
}

void ULTitanMovementComponent::HandleRotationFadeProgress(float Value)
{
	// Value: 1 -> 0
	AActor* Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return;
	}

	ULHookComponent* HookComp = GetHookComponent();
	if (!IsValid(HookComp))
	{
		return;
	}

	FRotator NewRotation = Owner->GetActorRotation();
	NewRotation.Roll = 0.f;
	NewRotation.Pitch = 0.f;

	FRotator LerpedRotation = UKismetMathLibrary::RLerp(NewRotation, Owner->GetActorRotation(), Value, true);
	Owner->SetActorRotation(LerpedRotation);

	if (FMath::IsNearlyEqual(Value, 0.f, 0.01f) || (HookComp->IsRightHookAttached() && HookComp->IsLeftHookAttached()))
	{
		bOrientRotationToMovement = true;
	}
}

void ULTitanMovementComponent::StartBoost(const FVector& HookLocation)
{
	if (bIsBoosting)
	{
		return;
	}

	MaxAcceleration = BoostAcceleration;
	GroundFriction = BoostGroundFriction;
	BrakingDecelerationWalking = BoostDecelerationWalking;

	bIsBoosting = true;

	const FVector OwnerLocation = GetOwner()->GetActorLocation();
	const FVector BoostDirection = (HookLocation - OwnerLocation).GetSafeNormal();

	AddImpulse(BoostDirection * BoostStartForce + FVector::UpVector * 1000.f, true);

	BoostFadeInTimeline.PlayFromStart();

	OnBeginBoost.Broadcast();
}

void ULTitanMovementComponent::EndBoost()
{
	if (!bIsBoosting)
	{
		return;
	}

	BoostFadeInTimeline.Stop();
	EndBoostFadeTimeline.PlayFromStart();
	SwingFadeInTimeline.PlayFromStart();

	OnEndBoost.Broadcast();
}

void ULTitanMovementComponent::SetIsBoostFade(bool bInIsBoostFade)
{
	if (bIsBoostFade != bInIsBoostFade)
	{
		bIsBoostFade = bInIsBoostFade;
	}
}

void ULTitanMovementComponent::HandleBoostFadeInProgress(float Value)
{
	// Value: 0 -> 1
	if (!IsBoosting())
	{
		return;
	}

	BoostForceMultiplier = Value;

	if (FMath::IsNearlyEqual(Value, 1.0f, 0.01f))
	{
		SetIsBoostFade(false);
		bIsBoosting = false;
	}
	else
	{
		SetIsBoostFade(true);
	}
}

void ULTitanMovementComponent::HandleBoostFadeOutProgress(float Value)
{
	// Value: 1 -> 0
	if (IsBoosting())
	{
		return;
	}

	BoostForceMultiplier = Value;

	float NewVelocitySize = UKismetMathLibrary::Lerp(MaxAirVelocity, MaxAirBoostVelocity, BoostForceMultiplier);
	Velocity = UKismetMathLibrary::ClampVectorSize(Velocity, 0.f, NewVelocitySize);

	if (FMath::IsNearlyEqual(Value, 0.f, 0.01f))
	{
		SetIsBoostFade(false);
	}
	else
	{
		SetIsBoostFade(true);
	}
}

void ULTitanMovementComponent::HandleEndBoostFadeProgress(float Value)
{
	// Value: 1 -> 0
	if (!IsBoosting())
	{
		return;
	}

	GroundFriction = UKismetMathLibrary::Lerp(OriginGroundFriction, GroundFriction, Value);
	BrakingDecelerationWalking = UKismetMathLibrary::Lerp(OriginDecelerationWalking, BrakingDecelerationWalking, Value);
	MaxAcceleration = UKismetMathLibrary::Lerp(OriginAcceleration, MaxAcceleration, Value);

	if (FMath::IsNearlyEqual(Value, 0.f, 0.01f))
	{
		bIsBoosting = false;
	}
}

void ULTitanMovementComponent::UpdateBoostForce()
{
	if (IsBoosting())
	{
		CalculateBoostAndAddForce();
	}
	else
	{
		CalculateSwingArcAndAddForce();
	}
}

void ULTitanMovementComponent::CalculateBoostAndAddForce()
{
	ULHookComponent* HookComp = GetHookComponent();
	if (!HookComp)
	{
		return;
	}

	if (!HookComp->IsRightHookAttached() && !HookComp->IsLeftHookAttached())
	{
		return;
	}

	FVector AttractionLocation;
	if (!HookComp->GetCurrentHookAttractionLocation(AttractionLocation))
	{
		return;
	}

	const FVector Direction = (AttractionLocation - GetOwner()->GetActorLocation()).GetSafeNormal();
	float Size = FVector::Distance(AttractionLocation, GetOwner()->GetActorLocation());

	Size = UKismetMathLibrary::MapRangeClamped(Size, 0.f, 4000.f, 2000.f, 3000.f);

	FVector Force = Direction * Size * BoostForceMultiplier;
	Force.Z = 10000.f;

	AddForce(Force);
}

void ULTitanMovementComponent::CalculateSwingArcAndAddForce()
{
	if (IsMovingOnGround())
	{
		return;
	}

	ULHookComponent* HookComp = GetHookComponent();
	if (!HookComp)
	{
		return;
	}

	if (!HookComp->IsRightHookAttached() && !HookComp->IsLeftHookAttached())
	{
		return;
	}

	FVector AttractionLocation;
	if (!HookComp->GetCurrentHookAttractionLocation(AttractionLocation))
	{
		return;
	}

	FVector NewVelocity = UKismetMathLibrary::ClampVectorSize(Velocity, 400.f, MaxAirVelocity);
	const FVector AttractionDirection = (GetOwner()->GetActorLocation() - AttractionLocation).GetSafeNormal();

	NewVelocity = AttractionDirection * NewVelocity.Dot(AttractionDirection) * -2.f;

	if (!FMath::IsNearlyEqual(-AttractionDirection.Dot(NewVelocity.GetSafeNormal()), 1.f, 0.1f))
	{
		return;
	}

	AddForce(NewVelocity * SwingForceMultiplier * 500.f);
}

void ULTitanMovementComponent::HandleSwingFadeInProgress(float Value)
{
	// Value: 0 -> 1
	ULHookComponent* HookComp = GetHookComponent();
	if (!HookComp)
	{
		return;
	}

	if (!HookComp->IsRightHookAttached() && !HookComp->IsLeftHookAttached())
	{
		return;
	}

	SwingForceMultiplier = Value;
}
