// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LCameraMode.h"
#include "LCameraMode_ThirdPerson.generated.h"

class UCurveVector;

/**
 * ULCameraMode_ThirdPerson
 *
 *	A basic third person camera mode.
 */
UCLASS(Abstract, Blueprintable)
class L1_API ULCameraMode_ThirdPerson : public ULCameraMode
{
	GENERATED_BODY()
	
public:
	ULCameraMode_ThirdPerson(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void UpdateView(float DeltaTime) override;

protected:

	// Curve that defines local-space offsets from the target using the view pitch to evaluate the curve.
	// 기존에 Spring Arm에서 사용하지 못한 Detail한 부분을 Curve로 제어 가능
	UPROPERTY(EditDefaultsOnly, Category = "Third Person")
	TObjectPtr<const UCurveVector> TargetOffsetCurve;
};
