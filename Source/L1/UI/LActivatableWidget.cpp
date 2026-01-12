// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/LActivatableWidget.h"

#include "Editor/WidgetCompilerLog.h"
#include "LActivatableWidget.h"


ULActivatableWidget::ULActivatableWidget(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}

TOptional<FUIInputConfig> ULActivatableWidget::GetDesiredInputConfig() const
{
	// ELWidgetInputMode에 따른 input config 설정
	// ECommonInputMode에 따라 Input의 흐름을 Game/Menu, Game, Menu로 나누는 것이 가능
	// 예시로 Menu 창에 들어간 경우 Game Input을 보내지 않고 싶을 때 용이
	// Menu 모드인데 마우스 누를 때 총이 발사되면 안됨.
	switch (InputConfig)
	{
	case ELWidgetInputMode::GameAndMenu:
		return FUIInputConfig(ECommonInputMode::All, GameMouseCaptureMode);
	case ELWidgetInputMode::Game:
		return FUIInputConfig(ECommonInputMode::Game, GameMouseCaptureMode);
	case ELWidgetInputMode::Menu:
		return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
	case ELWidgetInputMode::Default:
	default:
		return TOptional<FUIInputConfig>();
	}
}

FReply ULActivatableWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	FReply Reply = Super::NativeOnKeyDown(InGeometry, InKeyEvent);

	if (DeactivateKey.IsValid() && InKeyEvent.GetKey() == DeactivateKey && InKeyEvent.IsRepeat() == false)
	{
		DeactivateWidget();
		return FReply::Handled();
	}

	return Reply;
}
