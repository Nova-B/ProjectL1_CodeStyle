// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/LHUDLayout.h"
#include "LTitanInGameWidget.generated.h"

class UImage;
class ALTitanCharacter;
class ULHookComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSmartAimModeChanged, bool, bIsSmartAiming);

/**
 * ULTitanInGameWidget - InGame HUD Layout for Titan hook system
 * Displays crosshairs for default aim and smart aim modes
 */
UCLASS(Abstract, BlueprintType, Blueprintable, Meta = (DisplayName = "Titan InGame HUD", Category = "Titan|HUD"))
class TITANRUNTIME_API ULTitanInGameWidget : public ULHUDLayout
{
	GENERATED_BODY()

public:
	ULTitanInGameWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Delegate broadcast when smart aim mode changes */
	UPROPERTY(BlueprintAssignable, Category = "Titan|UI")
	FOnSmartAimModeChanged OnSmartAimModeChanged;

protected:
	/** Default crosshair image - shown in normal aim mode */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> DefaultAim;

	/** Left smart aim crosshair - shown in smart aim mode */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> SmartAimLeft;

	/** Right smart aim crosshair - shown in smart aim mode */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> SmartAimRight;

	/** Interpolation speed for smart aim crosshair movement */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Titan|Crosshair")
	float SmartAimInterpSpeed = 12.5f;

	/** Default smart aim X offset from center */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Titan|Crosshair")
	float DefaultSmartAimX = 160.f;

	/** Default crosshair color (no target) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Titan|Crosshair")
	FSlateColor DefaultCrosshairColor = FSlateColor(FLinearColor::White);

	/** Crosshair color when target is found */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Titan|Crosshair")
	FSlateColor AimedCrosshairColor = FSlateColor(FLinearColor::Green);

private:
	/** Get the owning Titan character */
	ALTitanCharacter* GetOwnerTitanCharacter();

	/** Update crosshair position and color each frame */
	void UpdateCrosshair(float DeltaTime);

	/** Convert world location to viewport center offset */
	void WorldToViewportCenterOffset(APlayerController* PC, const FVector& WorldLocation, FVector2D& OutOffset);

	/** Switch between normal and smart aim mode */
	UFUNCTION()
	void SwitchAimMode(bool bIsSmartAiming);

	/** Get crosshair color based on hit result */
	FSlateColor GetCrosshairColor(bool bIsHit) const;

	/** Perform line trace from camera for default aim */
	bool TraceFromCamera(FHitResult& OutHitResult) const;

private:
	/** Cached reference to owner character */
	UPROPERTY()
	TWeakObjectPtr<ALTitanCharacter> CachedOwnerCharacter;

	/** Previous smart aim state for detecting changes */
	bool bWasSmartAiming = false;
};
