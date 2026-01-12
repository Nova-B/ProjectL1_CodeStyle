// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CommonActivatableWidget.h"
#include "LActivatableWidget.generated.h"

struct FUIInputConfig;

// Input 처리 방식 정의
UENUM(BlueprintType)
enum class ELWidgetInputMode : uint8
{
	Default,
	GameAndMenu,
	Game,
	Menu
};

/**
 * CommonActivatableWidget 주석을 보면 길게 설명이 나와있다.
 * 크게 두 가지 특성을 가지는데
 * 1. Widget Layout과 Widget Instance를 구분하는 용도, CommonWidgetLayout은 Layout을 정의
 * - 런타임 활성화/비활성화 가능
 * - WidgetTree에서 제거하지 않고 껐다 켰다(활성화/비활성화) 할 수 있다.
 * 2. Input(Mouse or Keyboard, Gamepad 등)에 따른 처리 방법을 정의 가능 -> 사용하기 편리
 */
UCLASS()
class L1_API ULActivatableWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	ULActivatableWidget(const FObjectInitializer& ObjectInitializer);

	// UCommonActivatableWidget Interface
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	// Input 처리 방식
	UPROPERTY(EditDefaultsOnly, Category = Input)
	ELWidgetInputMode InputConfig = ELWidgetInputMode::Default;

	// Mouse 처리 방식
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	EMouseCaptureMode GameMouseCaptureMode = EMouseCaptureMode::CapturePermanently;

protected:
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

protected:
	// TODO: Switch to InputAction
	UPROPERTY(EditDefaultsOnly)
	FKey DeactivateKey;
};
