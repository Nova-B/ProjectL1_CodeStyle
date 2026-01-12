// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Engine/World.h"
#include "GameplayTagContainer.h"
#include "LCameraMode.generated.h"

class ULCameraComponent;

/**
 * FLyraCameraModeView
 *
 *	View data produced by the camera mode that is used to blend camera modes.
 *  렌더링 할 영역에 대한 정보
 */
struct FLCameraModeView
{
public:

	FLCameraModeView();

	void Blend(const FLCameraModeView& Other, float OtherWeight);

public:

	FVector Location;
	FRotator Rotation;
	FRotator ControlRotation;
	float FieldOfView;
};

/**
 * ELCameraModeBlendFunction
 *
 *	Blend function used for transitioning between camera modes.
 */
UENUM(BlueprintType)
enum class ELCameraModeBlendFunction : uint8
{
	// Does a simple linear interpolation.
	Linear,

	//Expotent 값에 의해 조정된다
	
	// Immediately accelerates, but smoothly decelerates into the target.  Ease amount controlled by the exponent.
	EaseIn,

	// Smoothly accelerates, but does not decelerate into the target.  Ease amount controlled by the exponent.
	EaseOut,

	// Smoothly accelerates and decelerates.  Ease amount controlled by the exponent.
	EaseInOut,

	COUNT	UMETA(Hidden)
};

/**
 * ULCameraMode
 *
 *	Base class for all camera modes.
 *	카메라 블렌딩 대상 유닛
 */
UCLASS(Abstract, NotBlueprintable)
class ULCameraMode : public UObject
{
	GENERATED_BODY()

public:
	ULCameraMode(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	ULCameraComponent* GetLCameraComponent() const;

	AActor* GetTargetActor() const;

	const FLCameraModeView& GetCameraModeView() const { return View; }

	// Called when this camera mode is activated on the camera mode stack.
	virtual void OnActivation() {};

	// Called when this camera mode is deactivated on the camera mode stack.
	virtual void OnDeactivation() {};

	void UpdateCameraMode(float DeltaTime);

	float GetBlendTime() const { return BlendTime; }
	float GetBlendWeight() const { return BlendWeight; }
	void SetBlendWeight(float Weight);

protected:

	virtual FVector GetPivotLocation() const;
	virtual FRotator GetPivotRotation() const;

	virtual void UpdateView(float DeltaTime);
	virtual void UpdateBlending(float DeltaTime);

protected:
	// View output produced by the camera mode.
	FLCameraModeView View;

	// The horizontal field of view (in degrees).
	UPROPERTY(EditDefaultsOnly, Category = "View", Meta = (UIMin = "5.0", UIMax = "170", ClampMin = "5.0", ClampMax = "170.0"))
	float FieldOfView;

	// Minimum view pitch (in degrees).
	UPROPERTY(EditDefaultsOnly, Category = "View", Meta = (UIMin = "-89.9", UIMax = "89.9", ClampMin = "-89.9", ClampMax = "89.9"))
	float ViewPitchMin;

	// Maximum view pitch (in degrees).
	UPROPERTY(EditDefaultsOnly, Category = "View", Meta = (UIMin = "-89.9", UIMax = "89.9", ClampMin = "-89.9", ClampMax = "89.9"))
	float ViewPitchMax;

	// How long it takes to blend in this mode.
	// 얼마 동안 Blend를 진행할 것인가.
	UPROPERTY(EditDefaultsOnly, Category = "Blending")
	float BlendTime;

	// Function used for blending.
	UPROPERTY(EditDefaultsOnly, Category = "Blending")
	ELCameraModeBlendFunction BlendFunction;

	// Exponent used by blend functions to control the shape of the curve.
	UPROPERTY(EditDefaultsOnly, Category = "Blending")
	float BlendExponent;

	// Linear blend alpha used to determine the blend weight.
	// 선형적인 [0,1] 사이의 값
	float BlendAlpha;

	// Blend weight calculated using the blend alpha and function.
	// CameraMode의 최종 Blend값. 시간에 따른 Blend 비율
	float BlendWeight;
};

/**
 * ULCameraModeStack
 *
 *	Stack used for blending camera modes.
 *	카메라 블렌딩을 담당하는 객체
 *  Stack인데 제일 나중에 들어온 CameraMode가 0번에 들어감.
 */
UCLASS()
class ULCameraModeStack : public UObject
{
	GENERATED_BODY()

public:

	ULCameraModeStack(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	void PushCameraMode(TSubclassOf<ULCameraMode> CameraModeClass);

	bool EvaluateStack(float DeltaTime, FLCameraModeView& OutCameraModeView);

protected:
	ULCameraMode* GetCameraModeInstance(TSubclassOf<ULCameraMode> CameraModeClass);

	void UpdateStack(float DeltaTime);
	void BlendStack(FLCameraModeView& OutCameraModeView) const;
protected:

	bool bIsActive;

	UPROPERTY()
	TArray<TObjectPtr<ULCameraMode>> CameraModeInstances;

	UPROPERTY()
	TArray<TObjectPtr<ULCameraMode>> CameraModeStack;
};
