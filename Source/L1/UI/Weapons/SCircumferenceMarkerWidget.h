// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Styling/CoreStyle.h"
#include "Widgets/Accessibility/SlateWidgetAccessibleTypes.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SLeafWidget.h"

#include "SCircumferenceMarkerWidget.generated.h"

class FPaintArgs;
class FSlateRect;
class FSlateWindowElementList;
class FWidgetStyle;
struct FGeometry;
struct FSlateBrush;

USTRUCT(BlueprintType)
struct FCircumferenceMarkerEntry
{
	GENERATED_BODY()

	// The angle to place this marker around the circle (in degrees)
	//원 위에서 마커를 위치시킬 각도 (도 단위)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ForceUnits = deg))
	float PositionAngle = 0.0f;

	// The angle to rotate the marker image (in degrees)
	//마커 이미지 자체를 회전시킬 각도
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ForceUnits = deg))
	float ImageRotationAngle = 0.0f;
};

//조준경에서 막대 모양 마커 slate

class SCircumferenceMarkerWidget : public SLeafWidget
{
	//Slate 생성자에서 초기화하려면 필요한 로직
	SLATE_BEGIN_ARGS(SCircumferenceMarkerWidget)
		: _MarkerBrush(FCoreStyle::Get().GetBrush("Throbber.CircleChunk"))
		, _Radius(48.0f)
		{
		}
		/** What each marker on the circumference looks like */
		SLATE_ARGUMENT(const FSlateBrush*, MarkerBrush)
		/** At which angles should a marker be drawn */
		SLATE_ARGUMENT(TArray<FCircumferenceMarkerEntry>, MarkerList)
		/** The radius of the circle */
		SLATE_ATTRIBUTE(float, Radius)
		/** The color and opacity of the marker */
		SLATE_ATTRIBUTE(FSlateColor, ColorAndOpacity)
	SLATE_END_ARGS()

public:
	SCircumferenceMarkerWidget();

	void Construct(const FArguments& InArgs);

	//~SWidget interface
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;
	virtual FVector2D ComputeDesiredSize(float) const override;

	// volatile : 컴파일러가 변수의 값을 캐싱하거나 최적화하지 못하도록 막는 키워드
	
	//컴파일러는 해당 변수를 레지스터에 캐싱하거나 재정렬하지 않음
	//하지만 volatile은 멀티스레딩을 위한 동기화 보장은 안 됨

	// 의미
	//true : "이 위젯은 매 프레임마다 변할 수 있으니 캐싱하지 마라"
	//false : "이 위젯은 거의 안 바뀌니까 레이아웃, 트랜스폼, 페인팅을 캐싱해도 된다"

	//레이더, 체력바, 회전 마커 등 지속적으로 바뀌는 UI일 때
	//Tick()에서 속성이 바뀌거나, 사용자 입력에 따라 자주 갱신될 때
	//이런 경우엔 성능을 희생하고서라도 항상 최신 상태를 유지해야 하므로 캐싱을 방지한다
	virtual bool ComputeVolatility() const override { return true; }
	//~End of SWidget interface

	void SetRadius(float NewRadius);
	void SetMarkerList(TArray<FCircumferenceMarkerEntry>& NewMarkerList);

private:
	//마커를 회전 + 위치시키는 Slate Transform 계산 함수
	FSlateRenderTransform GetMarkerRenderTransform(const FCircumferenceMarkerEntry& Marker, const float BaseRadius, const float HUDScale) const;

private:
	/** What each marker on the circumference looks like */
	const FSlateBrush* MarkerBrush;

	/** Angles around the reticle center to place ReticleCornerImage icons */
	TArray<FCircumferenceMarkerEntry> MarkerList;

	/** The radius of the circle */
	TAttribute<float> Radius;

	/** Color and opacity of the markers */
	TAttribute<FSlateColor> ColorAndOpacity;
	bool bColorAndOpacitySet;

	/** Whether reticle corner images are placed outside the spread radius */
	//@TODO: Make this a 0-1 float alignment instead (e.g., inside/on/outside the radius)?
	uint8 bReticleCornerOutsideSpreadRadius : 1;
};
