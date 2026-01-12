// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/TimelineComponent.h"
#include "LTitanMovementComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnBeginBoost);
DECLARE_MULTICAST_DELEGATE(FOnEndBoost);

class ULHookComponent;

/**
 * ULTitanMovementComponent - Character movement with boost and swing mechanics
 * Handles boost acceleration, swing physics, and rotation blending during hook movement
 */
UCLASS()
class TITANRUNTIME_API ULTitanMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	ULTitanMovementComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//~ Boost Interface
	UFUNCTION(BlueprintCallable, Category = "Titan|Movement")
	void StartBoost(const FVector& HookLocation);

	UFUNCTION(BlueprintCallable, Category = "Titan|Movement")
	void EndBoost();

	UFUNCTION(BlueprintPure, Category = "Titan|Movement")
	bool IsBoosting() const { return bIsBoosting; }

	UFUNCTION(BlueprintPure, Category = "Titan|Movement")
	bool IsBoostFade() const { return bIsBoostFade; }

	void SetIsBoostFade(bool bInIsBoostFade);

	//~ Delegates
	FOnBeginBoost OnBeginBoost;
	FOnEndBoost OnEndBoost;

private:
	//~ Event Binding
	void BindEvents();
	void BindTimelineFunctions();

	ULHookComponent* GetHookComponent();

	UPROPERTY()
	TWeakObjectPtr<ULHookComponent> CachedHookComponent;

	//~ Hooked Rotation
	void UpdateRotationDuringHooked(float InDeltaTime);

	UFUNCTION()
	void OnBeginHooked();

	UFUNCTION()
	void OnNoLongerHooked();

	UFUNCTION()
	void HandleRotationFadeProgress(float Value);

	UPROPERTY(EditDefaultsOnly, Category = "Rotation")
	UCurveFloat* RotationFadeCurve = nullptr;

	FTimeline RotationFadeTimeline;

	static constexpr float MaxSidewayCharacterAngle = 35.f;
	static constexpr float MaxSidewayCharacterAngleBoosting = 75.f;

	//~ Boost
	UFUNCTION()
	void HandleBoostFadeInProgress(float Value);

	UFUNCTION()
	void HandleBoostFadeOutProgress(float Value);

	UFUNCTION()
	void HandleEndBoostFadeProgress(float Value);

	void UpdateBoostForce();
	void CalculateBoostAndAddForce();

	// Constants
	static constexpr float BoostAcceleration = 5000.f;
	static constexpr float BoostGroundFriction = 0.1f;
	static constexpr float BoostDecelerationWalking = 1000.f;

	static constexpr float OriginAcceleration = 2048.f;
	static constexpr float OriginGroundFriction = 2.f;
	static constexpr float OriginDecelerationWalking = 2000.f;

	static constexpr float BoostStartForce = 3000.f;

	static constexpr float MaxAirVelocity = 2000.f;
	static constexpr float MaxAirBoostVelocity = 3000.f;

	// Curves
	UPROPERTY(EditDefaultsOnly, Category = "Boost")
	UCurveFloat* BoostFadeInCurve = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Boost")
	UCurveFloat* BoostFadeOutCurve = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Boost")
	UCurveFloat* EndBoostFadeCurve = nullptr;

	// Timelines
	FTimeline BoostFadeInTimeline;
	FTimeline BoostFadeOutTimeline;
	FTimeline EndBoostFadeTimeline;

	float BoostForceMultiplier = 1.0f;
	bool bIsBoosting = false;
	bool bIsBoostFade = false;

	//~ Swing
	void CalculateSwingArcAndAddForce();

	UFUNCTION()
	void HandleSwingFadeInProgress(float Value);

	UPROPERTY(EditDefaultsOnly, Category = "Swing")
	UCurveFloat* SwingFadeInCurve = nullptr;

	FTimeline SwingFadeInTimeline;

	float SwingForceMultiplier = 1.0f;
};
