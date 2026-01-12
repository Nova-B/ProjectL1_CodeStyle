// Fill out your copyright notice in the Description page of Project Settings.


#include "SCircumferenceMarkerWidget.h"
#include "Engine/UserInterfaceSettings.h"
#include "Styling/SlateBrush.h"

SCircumferenceMarkerWidget::SCircumferenceMarkerWidget()
{
}

void SCircumferenceMarkerWidget::Construct(const FArguments& InArgs)
{
	// 마커 이미지 브러시 설정 (예: 원형 조각 이미지)
	MarkerBrush = InArgs._MarkerBrush;

	// 마커 리스트 복사 (각 마커의 위치, 회전 각도 포함)
	MarkerList = InArgs._MarkerList;

	// 원의 반지름 설정
	Radius = InArgs._Radius;

	// 색상/투명도 속성이 명시적으로 설정되었는지 저장
	bColorAndOpacitySet = InArgs._ColorAndOpacity.IsSet();

	// 색상/투명도 속성 저장
	ColorAndOpacity = InArgs._ColorAndOpacity;
}

int32 SCircumferenceMarkerWidget::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	// [1] 부모 위젯이 활성화되어 있는지 확인
	const bool bIsEnabled = ShouldBeEnabled(bParentEnabled);

	// [2] 활성화 여부에 따라 효과 설정
	const ESlateDrawEffect DrawEffects = bIsEnabled ? ESlateDrawEffect::None : ESlateDrawEffect::DisabledEffect;

	// [3] 현재 위젯의 중앙 좌표 계산 (0.5f, 0.5f는 비율 기준)
	const FVector2D LocalCenter = AllottedGeometry.GetLocalPositionAtCoordinates(FVector2D(0.5f, 0.5f));

	// [4] 마커를 그릴 수 있는 조건 확인
	const bool bDrawMarkers = (MarkerList.Num() > 0) && (MarkerBrush != nullptr);

	if (bDrawMarkers)
	{
		// [5] 사용할 마커 색상 결정
		const FLinearColor MarkerColor = bColorAndOpacitySet
			? ColorAndOpacity.Get().GetColor(InWidgetStyle) // 사용자 지정
			: (InWidgetStyle.GetColorAndOpacityTint() * MarkerBrush->GetTint(InWidgetStyle)); // 기본 색상 * 브러시 틴트

		// [6] 알파 값이 충분할 때만 그리기
		if (MarkerColor.A > KINDA_SMALL_NUMBER)
		{
			const float BaseRadius = Radius.Get(); // 마커를 배치할 원 반지름
			const float ApplicationScale = GetDefault<UUserInterfaceSettings>()->ApplicationScale; // UI 스케일

			// [7] 마커 리스트 순회하며 개별 그리기
			for (const FCircumferenceMarkerEntry& Marker : MarkerList)
			{
				// 마커 위치/회전 변환값 계산
				const FSlateRenderTransform MarkerTransform = GetMarkerRenderTransform(Marker, BaseRadius, ApplicationScale);

				// 마커 이미지 그릴 위치 계산
				const FPaintGeometry Geometry = AllottedGeometry.ToPaintGeometry(
					MarkerBrush->ImageSize, // 크기
					FSlateLayoutTransform(LocalCenter - (MarkerBrush->ImageSize * 0.5f)), // 위치: 중앙 정렬
					MarkerTransform, // 회전 + 배치
					FVector2D(0.0f, 0.0f) // 패딩 없음
				);

				// 마커 그리기
				FSlateDrawElement::MakeBox(OutDrawElements, LayerId, Geometry, MarkerBrush, DrawEffects, MarkerColor);
			}
		}
	}

	// NOTE: 여러 레이어를 그리는 경우엔 LayerId를 증가시켜야 함
	return LayerId; // 또는 return LayerId + 1;
}

FVector2D SCircumferenceMarkerWidget::ComputeDesiredSize(float) const
{
	check(MarkerBrush);

	// 현재 설정된 반지름 값
	const float SampledRadius = Radius.Get();

	// 위젯이 커버해야 하는 전체 영역 계산
	// 마커 크기 + 반지름 * 2 (양방향 고려)
	// → 마커가 원의 외곽에 배치되므로, 해당 크기를 보장해야 함
	return FVector2D(
		(MarkerBrush->ImageSize.X + SampledRadius) * 2.0f,
		(MarkerBrush->ImageSize.Y + SampledRadius) * 2.0f
	);
}

void SCircumferenceMarkerWidget::SetRadius(float NewRadius)
{
	if (Radius.IsBound() || (Radius.Get() != NewRadius))
	{
		Radius = NewRadius;
		Invalidate(EInvalidateWidgetReason::Layout);
	}
}

void SCircumferenceMarkerWidget::SetMarkerList(TArray<FCircumferenceMarkerEntry>& NewMarkerList)
{
	MarkerList = NewMarkerList;
}

FSlateRenderTransform SCircumferenceMarkerWidget::GetMarkerRenderTransform(const FCircumferenceMarkerEntry& Marker, const float BaseRadius, const float HUDScale) const
{
	// [1] 마커를 배치할 원의 반지름을 X, Y 방향으로 계산
	float XRadius = BaseRadius;
	float YRadius = BaseRadius;

	// 마커를 원의 바깥쪽에 배치할 경우 반지름 증가
	if (bReticleCornerOutsideSpreadRadius)
	{
		XRadius += MarkerBrush->ImageSize.X * 0.5f;
		YRadius += MarkerBrush->ImageSize.X * 0.5f;
	}

	// [2] 마커 자체를 회전시킬 회전 각도 (라디안)
	const float LocalRotationRadians = FMath::DegreesToRadians(Marker.ImageRotationAngle);

	// [3] 마커가 위치할 원의 각도 (라디안)
	const float PositionAngleRadians = FMath::DegreesToRadians(Marker.PositionAngle);

	// [4] 이미지 중심을 기준으로 회전시키는 트랜스폼
	// 회전 시 중심 이동을 고려해야 하므로 이동→회전→복귀 순서로 구성
	
	// ex
	//마커 이미지: 32x32
	//중심: (16, 16)
	//(0, 0) →(-16, -16)로 이동 = 중심을 원점으로

	//회전 적용

	//(+16, +16) 이동해서 원래 자리로 복귀

	//이렇게 해야 이미지가 제자리에서 회전하는 효과가 난다.

	FSlateRenderTransform RotateAboutOrigin = Concatenate(
		FVector2D(-MarkerBrush->ImageSize.X * 0.5f, -MarkerBrush->ImageSize.Y * 0.5f), // 기준점을 이미지 중심으로 이동
		FQuat2D(LocalRotationRadians), // 이미지 회전
		FVector2D(MarkerBrush->ImageSize.X * 0.5f, MarkerBrush->ImageSize.Y * 0.5f) // 원래 위치로 되돌림
	);

	// [5] 마커를 원 둘레에 배치할 위치 계산
	//   원 위 위치는 삼각함수로 계산: (x = r*sin(θ), y = -r*cos(θ))
	//   - θ: 마커 각도 (라디안)
	//   - HUDScale: 해상도에 따라 크기 조정
	FVector2D MarkerOffset(
		XRadius * FMath::Sin(PositionAngleRadians) * HUDScale,
		-YRadius * FMath::Cos(PositionAngleRadians) * HUDScale
	);

	// [6] 최종 변환 트랜스폼 = 회전 + 위치 이동
	return TransformCast<FSlateRenderTransform>(Concatenate(RotateAboutOrigin, MarkerOffset));
}


