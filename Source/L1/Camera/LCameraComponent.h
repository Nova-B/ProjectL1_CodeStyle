// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "LCameraComponent.generated.h"

class ULCameraMode;
class ULCameraModeStack;

//template forward declaration
template <class TClass> class TSubclassOf;

// (return type, delegate name)
DECLARE_DELEGATE_RetVal(TSubclassOf<ULCameraMode>, FLCameraModeDelegate);

/**
 * ULCameraComponent
 *
 *	The base camera component class used by this project.
 */
UCLASS()
class L1_API ULCameraComponent : public UCameraComponent
{
	GENERATED_BODY()
	
public:

	ULCameraComponent(const FObjectInitializer& ObjectInitializer);

	// Returns the camera component if one exists on the specified actor.
	UFUNCTION(BlueprintPure, Category = "L|Camera")
	static ULCameraComponent* FindCameraComponent(const AActor* Actor) { return (Actor ? Actor->FindComponentByClass<ULCameraComponent>() : nullptr); }

	// Returns the target actor that the camera is looking at.
	virtual AActor* GetTargetActor() const { return GetOwner(); }

	// Delegate used to query for the best camera mode.
	FLCameraModeDelegate DetermineCameraModeDelegate;

protected:

	virtual void OnRegister() override;
	virtual void GetCameraView(float DeltaTime, FMinimalViewInfo& DesiredView) override;

	virtual void UpdateCameraModes();

protected:

	// Stack used to blend the camera modes.
	// 카메라의 블린딩 기능을 지원하는 stack
	UPROPERTY()
	TObjectPtr<ULCameraModeStack> CameraModeStack;

	// Offset applied to the field of view.  The offset is only for one frame, it gets cleared once it is applied.
	float FieldOfViewOffset;
};
