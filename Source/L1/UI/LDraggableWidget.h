// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/LActivatableWidget.h"
#include "LDraggableWidget.generated.h"

class USizeBox;

/**
 * ULDraggableWidget
 * 마우스로 드래그하여 이동 가능한 Widget (RenderTransform 사용)
 */
UCLASS()
class L1_API ULDraggableWidget : public ULActivatableWidget
{
	GENERATED_BODY()

public:
	ULDraggableWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

protected:
	/** 드래그 영역으로 사용할 Widget (예: Title Bar). 없으면 전체 Widget이 드래그 영역 */
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, OptionalWidget = true))
	TObjectPtr<USizeBox> DragHandle;

	/** 드래그 중인지 여부 */
	UPROPERTY(BlueprintReadOnly, Category = "Drag")
	bool bIsDragging = false;

private:
	/** 드래그 시작 시 마우스 스크린 위치 */
	FVector2D DragStartMousePosition;

	/** 드래그 시작 시 Widget의 RenderTransform Translation */
	FVector2D DragStartWidgetTranslation;

	/** 주어진 로컬 좌표가 드래그 영역 내에 있는지 확인 */
	bool IsInDragZone(const FGeometry& InGeometry, const FVector2D& LocalPosition) const;
};
