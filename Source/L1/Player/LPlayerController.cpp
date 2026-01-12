// Fill out your copyright notice in the Description page of Project Settings.


#include "LPlayerController.h"
#include "LPlayerState.h"
#include "Camera/LPlayerCameraManager.h"

#include "AbilitySystem/LAbilitySystemComponent.h"

ALPlayerController::ALPlayerController(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	PlayerCameraManagerClass = ALPlayerCameraManager::StaticClass();
}

ALPlayerState* ALPlayerController::GetLPlayerState() const
{
	return CastChecked<ALPlayerState>(PlayerState, ECastCheckedType::NullAllowed);
}

ULAbilitySystemComponent* ALPlayerController::GetLAbilitySystemComponent() const
{
	const ALPlayerState* LyraPS = GetLPlayerState();
	return (LyraPS ? LyraPS->GetLAbilitySystemComponent() : nullptr);
}

void ALPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
	if (ULAbilitySystemComponent* LASC = GetLAbilitySystemComponent())
	{
		//그냥 틱에서 ProcessAbilityInput을 돌리면 한 틱내에 점프와 마우스 인풋이 처리되지 않을때
		//끊겨서 Input함수가 실행될 수 있기 때문
		LASC->ProcessAbilityInput(DeltaTime, bGamePaused);
	}

	Super::PostProcessInput(DeltaTime, bGamePaused);
}
