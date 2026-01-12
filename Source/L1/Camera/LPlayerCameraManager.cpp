// Fill out your copyright notice in the Description page of Project Settings.


#include "LPlayerCameraManager.h"

ALPlayerCameraManager::ALPlayerCameraManager(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	DefaultFOV = L_CAMERA_DEFAULT_FOV;
	ViewPitchMin = L_CAMERA_DEFAULT_PITCH_MIN;
	ViewPitchMax = L_CAMERA_DEFAULT_PITCH_MAX;
}
