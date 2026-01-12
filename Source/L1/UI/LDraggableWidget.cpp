// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/LDraggableWidget.h"
#include "Components/SizeBox.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LDraggableWidget)

ULDraggableWidget::ULDraggableWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULDraggableWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
}

FReply ULDraggableWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		const FVector2D LocalPosition = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());

		if (IsInDragZone(InGeometry, LocalPosition))
		{
			bIsDragging = true;

			// 드래그 시작 시 마우스 스크린 위치 저장
			DragStartMousePosition = InMouseEvent.GetScreenSpacePosition();
			// 현재 RenderTransform Translation 저장
			DragStartWidgetTranslation = GetRenderTransform().Translation;

			return FReply::Handled().CaptureMouse(TakeWidget());
		}
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply ULDraggableWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && bIsDragging)
	{
		bIsDragging = false;
		return FReply::Handled().ReleaseMouseCapture();
	}

	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

FReply ULDraggableWidget::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bIsDragging)
	{
		// 마우스 이동량 계산
		const FVector2D CurrentMousePosition = InMouseEvent.GetScreenSpacePosition();
		const FVector2D MouseDelta = CurrentMousePosition - DragStartMousePosition;

		// 새 위치 = 시작 위치 + 이동량
		const FVector2D NewTranslation = DragStartWidgetTranslation + MouseDelta;

		SetRenderTranslation(NewTranslation);

		return FReply::Handled();
	}

	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

bool ULDraggableWidget::IsInDragZone(const FGeometry& InGeometry, const FVector2D& LocalPosition) const
{
	// DragHandle이 지정되어 있으면 해당 영역에서만 드래그 가능
	if (IsValid(DragHandle))
	{
		const FGeometry HandleGeometry = DragHandle->GetCachedGeometry();
		const FVector2D HandleLocalPosition = HandleGeometry.AbsoluteToLocal(
			InGeometry.LocalToAbsolute(LocalPosition)
		);
		const FVector2D HandleSize = HandleGeometry.GetLocalSize();

		return HandleLocalPosition.X >= 0.0f && HandleLocalPosition.X <= HandleSize.X &&
			   HandleLocalPosition.Y >= 0.0f && HandleLocalPosition.Y <= HandleSize.Y;
	}

	// DragHandle이 없으면 전체 Widget 영역에서 드래그 가능
	return true;
}
