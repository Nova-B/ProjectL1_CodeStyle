// Fill out your copyright notice in the Description page of Project Settings.


#include "CommonLocalPlayer.h"

UCommonLocalPlayer::UCommonLocalPlayer()
	: Super()
{
	// Initialize any default values or properties here if needed
}

FDelegateHandle UCommonLocalPlayer::CallAndRegister_OnPlayerControllerSet(FPlayerControllerSetDelegate::FDelegate Delegate)
{
	APlayerController* PC = GetPlayerController(GetWorld());

	if (PC)
	{
		//이미 PlayerController가 설정되어 있다면, Delegate를 즉시 호출
		Delegate.Execute(this, PC);
	}

	// PlayerController가 설정되지 않은 경우, Delegate를 OnPlayerControllerSet에 등록
	return OnPlayerControllerSet.Add(Delegate);
}

FDelegateHandle UCommonLocalPlayer::CallAndRegister_OnPlayerStateSet(FPlayerStateSetDelegate::FDelegate Delegate)
{
	APlayerController* PC = GetPlayerController(GetWorld());
	APlayerState* PlayerState = PC ? PC->PlayerState : nullptr;

	if(PlayerState)
	{
		//이미 PlayerState가 설정되어 있다면, Delegate를 즉시 호출
		Delegate.Execute(this, PlayerState);
	}

	return OnPlayerStateSet.Add(Delegate);
}
