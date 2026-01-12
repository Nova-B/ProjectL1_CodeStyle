// Copyright Epic Games, Inc. All Rights Reserved.

#include "Character/LTitanAnimInstance.h"
#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"
#include "Component/LTitanMovementComponent.h"

ULTitanAnimInstance::ULTitanAnimInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTitanAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
}

void ULTitanAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void ULTitanAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// Update hook attachment states
	if (ULHookComponent* HookComp = GetHookComponent())
	{
		bIsRightHookAttached = HookComp->IsRightHookAttached();
		bIsLeftHookAttached = HookComp->IsLeftHookAttached();
		bIsHooked = HookComp->IsHooked();
	}

	// Update boost state
	if (ULTitanMovementComponent* MoveComp = GetTitanMovementComponent())
	{
		bIsBoosting = MoveComp->IsBoosting();
	}
}

void ULTitanAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
}

ALTitanCharacter* ULTitanAnimInstance::GetTitanCharacter()
{
	if (!CachedCharacter.IsValid())
	{
		CachedCharacter = Cast<ALTitanCharacter>(TryGetPawnOwner());
	}

	return CachedCharacter.Get();
}

ULHookComponent* ULTitanAnimInstance::GetHookComponent()
{
	if (!CachedHookComponent.IsValid())
	{
		if (ALTitanCharacter* Character = GetTitanCharacter())
		{
			CachedHookComponent = Character->GetHookComponent();
		}
	}

	return CachedHookComponent.Get();
}

ULTitanMovementComponent* ULTitanAnimInstance::GetTitanMovementComponent()
{
	if (!CachedMovementComponent.IsValid())
	{
		if (ALTitanCharacter* Character = GetTitanCharacter())
		{
			CachedMovementComponent = Character->GetTitanMovementComponent();
		}
	}

	return CachedMovementComponent.Get();
}
