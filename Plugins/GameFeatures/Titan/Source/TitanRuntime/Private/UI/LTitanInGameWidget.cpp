// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/LTitanInGameWidget.h"
#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

ULTitanInGameWidget::ULTitanInGameWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULTitanInGameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Initialize visibility - start in normal aim mode
	if (DefaultAim)
	{
		DefaultAim->SetVisibility(ESlateVisibility::Visible);
	}
	if (SmartAimLeft)
	{
		SmartAimLeft->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (SmartAimRight)
	{
		SmartAimRight->SetVisibility(ESlateVisibility::Collapsed);
	}

	bWasSmartAiming = false;
}

void ULTitanInGameWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	UpdateCrosshair(InDeltaTime);
}

ALTitanCharacter* ULTitanInGameWidget::GetOwnerTitanCharacter()
{
	if (CachedOwnerCharacter.IsValid())
	{
		return CachedOwnerCharacter.Get();
	}

	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		return nullptr;
	}

	CachedOwnerCharacter = Cast<ALTitanCharacter>(PC->GetPawn());
	return CachedOwnerCharacter.Get();
}

void ULTitanInGameWidget::UpdateCrosshair(float DeltaTime)
{
	ALTitanCharacter* TitanCharacter = GetOwnerTitanCharacter();
	if (!TitanCharacter)
	{
		return;
	}

	ULHookComponent* HookComp = TitanCharacter->GetHookComponent();
	if (!HookComp)
	{
		return;
	}

	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		return;
	}

	const bool bIsSmartAiming = HookComp->IsSmartAiming();

	// Detect smart aim mode change
	if (bIsSmartAiming != bWasSmartAiming)
	{
		SwitchAimMode(bIsSmartAiming);
		bWasSmartAiming = bIsSmartAiming;
	}

	if (bIsSmartAiming)
	{
		// Smart aim mode - update left and right crosshairs
		FVector2D LeftTargetLoc = FVector2D(-DefaultSmartAimX, 0.f);
		FVector2D RightTargetLoc = FVector2D(DefaultSmartAimX, 0.f);

		// Update left crosshair
		if (HookComp->IsFoundLeftSmartAim())
		{
			WorldToViewportCenterOffset(PC, HookComp->GetLeftSmartAimLocation(), LeftTargetLoc);
		}

		// Update right crosshair
		if (HookComp->IsFoundRightSmartAim())
		{
			WorldToViewportCenterOffset(PC, HookComp->GetRightSmartAimLocation(), RightTargetLoc);
		}

		// Smoothly interpolate positions
		if (SmartAimLeft)
		{
			FVector2D CurrentLeftPos = SmartAimLeft->GetRenderTransform().Translation;
			FVector2D NewLeftPos = UKismetMathLibrary::Vector2DInterpTo(
				CurrentLeftPos,
				LeftTargetLoc,
				DeltaTime,
				SmartAimInterpSpeed
			);
			SmartAimLeft->SetRenderTranslation(NewLeftPos);
			SmartAimLeft->SetBrushTintColor(GetCrosshairColor(HookComp->IsFoundLeftSmartAim()));
		}

		if (SmartAimRight)
		{
			FVector2D CurrentRightPos = SmartAimRight->GetRenderTransform().Translation;
			FVector2D NewRightPos = UKismetMathLibrary::Vector2DInterpTo(
				CurrentRightPos,
				RightTargetLoc,
				DeltaTime,
				SmartAimInterpSpeed
			);
			SmartAimRight->SetRenderTranslation(NewRightPos);
			SmartAimRight->SetBrushTintColor(GetCrosshairColor(HookComp->IsFoundRightSmartAim()));
		}
	}
	else
	{
		// Normal aim mode - update default crosshair color based on hit result
		if (DefaultAim)
		{
			FHitResult HitResult;
			bool bHit = TraceFromCamera(HitResult);
			DefaultAim->SetBrushTintColor(GetCrosshairColor(bHit));
		}
	}
}

void ULTitanInGameWidget::WorldToViewportCenterOffset(APlayerController* PC, const FVector& WorldLocation, FVector2D& OutOffset)
{
	if (!PC)
	{
		OutOffset = FVector2D::ZeroVector;
		return;
	}

	FVector2D ScreenPosition;
	if (UGameplayStatics::ProjectWorldToScreen(PC, WorldLocation, ScreenPosition, true))
	{
		int32 ViewportSizeX, ViewportSizeY;
		PC->GetViewportSize(ViewportSizeX, ViewportSizeY);

		// Calculate offset from viewport center
		OutOffset.X = ScreenPosition.X - (ViewportSizeX * 0.5f);
		OutOffset.Y = ScreenPosition.Y - (ViewportSizeY * 0.5f);
	}
}

void ULTitanInGameWidget::SwitchAimMode(bool bIsSmartAiming)
{
	if (bIsSmartAiming)
	{
		// Switch to smart aim mode
		if (DefaultAim)
		{
			DefaultAim->SetVisibility(ESlateVisibility::Collapsed);
		}
		if (SmartAimLeft)
		{
			SmartAimLeft->SetVisibility(ESlateVisibility::Visible);
			SmartAimLeft->SetRenderTranslation(FVector2D(-DefaultSmartAimX, 0.f));
		}
		if (SmartAimRight)
		{
			SmartAimRight->SetVisibility(ESlateVisibility::Visible);
			SmartAimRight->SetRenderTranslation(FVector2D(DefaultSmartAimX, 0.f));
		}
	}
	else
	{
		// Switch to normal aim mode
		if (DefaultAim)
		{
			DefaultAim->SetVisibility(ESlateVisibility::Visible);
		}
		if (SmartAimLeft)
		{
			SmartAimLeft->SetVisibility(ESlateVisibility::Collapsed);
		}
		if (SmartAimRight)
		{
			SmartAimRight->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	OnSmartAimModeChanged.Broadcast(bIsSmartAiming);
}

FSlateColor ULTitanInGameWidget::GetCrosshairColor(bool bIsHit) const
{
	return bIsHit ? AimedCrosshairColor : DefaultCrosshairColor;
}

bool ULTitanInGameWidget::TraceFromCamera(FHitResult& OutHitResult) const
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		return false;
	}

	APlayerCameraManager* CameraManager = PC->PlayerCameraManager;
	if (!CameraManager)
	{
		return false;
	}

	const FVector StartLocation = CameraManager->GetCameraLocation();
	const FVector EndLocation = StartLocation + (CameraManager->GetCameraRotation().Vector() * ULHookComponent::HookTraceLength);

	TArray<AActor*> IgnoreActors;
	if (ALTitanCharacter* TitanCharacter = CachedOwnerCharacter.Get())
	{
		IgnoreActors.Add(TitanCharacter);
	}

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActors(IgnoreActors);
	QueryParams.bTraceComplex = false;

	return GetWorld()->LineTraceSingleByChannel(
		OutHitResult,
		StartLocation,
		EndLocation,
		ECC_GameTraceChannel1,
		QueryParams
	);
}
