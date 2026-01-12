// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "LPlayerCameraManager.generated.h"

#define L_CAMERA_DEFAULT_FOV		(80.0f)
#define L_CAMERA_DEFAULT_PITCH_MIN	(-89.0f)
#define L_CAMERA_DEFAULT_PITCH_MAX	(89.0f)

/**
 * ALPlayerCameraManager
 *
 *	컨트롤러에 바인딩 되는 CameraManager
 *  언제든 컨트롤러의 캐릭터는 변경될 수 있으므로 CameraManager는 컨트롤러에 바인딩 되는 것이 합리적이다.
 *	The base player camera manager class used by this project.
 */
UCLASS()
class L1_API ALPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	
public:
	ALPlayerCameraManager(const FObjectInitializer& ObjectInitializer);

};
