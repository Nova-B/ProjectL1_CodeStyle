// Fill out your copyright notice in the Description page of Project Settings.


#include "LCameraMode.h"
#include "LCameraComponent.h"
#include "LPlayerCameraManager.h"

FLCameraModeView::FLCameraModeView() 
	: Location(ForceInit)
	, Rotation(ForceInit)
	, ControlRotation(ForceInit)
	, FieldOfView(L_CAMERA_DEFAULT_FOV)

{
}

void FLCameraModeView::Blend(const FLCameraModeView& Other, float OtherWeight)
{
	if (OtherWeight <= 0.0f)
	{
		return;
	}
	else if (OtherWeight >= 1.0f)
	{
		// OtherWeight가 1이면 현재 CameraMode의 View가 Blend 된 것으로
		// Lerp과정이 필요 없다.
		*this = Other;
		return;
	}

	Location = FMath::Lerp(Location, Other.Location, OtherWeight);

	const FRotator DeltaRotation = (Other.Rotation - Rotation).GetNormalized();
	Rotation = Rotation + (OtherWeight * DeltaRotation);

	const FRotator DeltaControlRotation = (Other.ControlRotation - ControlRotation).GetNormalized();
	ControlRotation = ControlRotation + (OtherWeight * DeltaControlRotation);

	FieldOfView = FMath::Lerp(FieldOfView, Other.FieldOfView, OtherWeight);
}

ULCameraMode::ULCameraMode(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	FieldOfView = L_CAMERA_DEFAULT_FOV;
	ViewPitchMin = L_CAMERA_DEFAULT_PITCH_MIN;
	ViewPitchMax = L_CAMERA_DEFAULT_PITCH_MAX;

	BlendTime = 0.5f;
	BlendAlpha = 1.0f;
	BlendWeight = 1.0f;
}

ULCameraComponent* ULCameraMode::GetLCameraComponent() const
{
	//CameraModeStack에서 생성할 때 CameraModeStack의 Outer로 설정한 덕분에 가능함
	//GetOuter()로 LCameraComponent를 가져올 수 있다.
	return CastChecked<ULCameraComponent>(GetOuter());
}

AActor* ULCameraMode::GetTargetActor() const
{
	//CameraModeStack에서 생성할 때 CameraModeStack의 Outer로 설정한 덕분에 가능함
	//GetOuter()로 LCameraComponent를 가져올 수 있다.
	const ULCameraComponent* LCameraComponent = GetLCameraComponent();

	return LCameraComponent->GetTargetActor();
}

void ULCameraMode::UpdateCameraMode(float DeltaTime)
{
	//Actor를 활용하여, PivotLocation, PivotRotation을 계산하여 View에 적용
	UpdateView(DeltaTime);
	//DeltaTime으로 BlendAlpha를 계산
	UpdateBlending(DeltaTime);
}

void ULCameraMode::SetBlendWeight(float Weight)
{
	BlendWeight = FMath::Clamp(Weight, 0.0f, 1.0f);

}

FVector ULCameraMode::GetPivotLocation() const
{
	const AActor* TargetActor = GetTargetActor();
	check(TargetActor);

	if (const APawn* TargetPawn = Cast<APawn>(TargetActor))
	{
		//BaseEyeHeight를 고려하여 ViewLocation을 반환함
		return TargetPawn->GetPawnViewLocation();
	}

	return TargetActor->GetActorLocation();
}

FRotator ULCameraMode::GetPivotRotation() const
{
	const AActor* TargetActor = GetTargetActor();
	check(TargetActor);

	if (const APawn* TargetPawn = Cast<APawn>(TargetActor))
	{
		//Controller의 Rotation을 반환함
		return TargetPawn->GetViewRotation();
	}

	return TargetActor->GetActorRotation();
}

void ULCameraMode::UpdateView(float DeltaTime)
{
	FVector PivotLocation = GetPivotLocation();
	FRotator PivotRotation = GetPivotRotation();

	PivotRotation.Pitch = FMath::ClampAngle(PivotRotation.Pitch, ViewPitchMin, ViewPitchMax);

	View.Location = PivotLocation;
	View.Rotation = PivotRotation;
	View.ControlRotation = View.Rotation;
	View.FieldOfView = FieldOfView;
}

void ULCameraMode::UpdateBlending(float DeltaTime)
{
	if (BlendTime > 0.0f)
	{
		//[0,1] 사이의 값으로 BlendAlpha를 계산
		BlendAlpha += (DeltaTime / BlendTime);
		BlendAlpha = FMath::Min(BlendAlpha, 1.0f);
	}
	else
	{
		BlendAlpha = 1.0f;
	}

	const float Exponent = (BlendExponent > 0.0f) ? BlendExponent : 1.0f;

	//BlendWeight값을 Function에 따라 재매핑
	switch (BlendFunction)
	{
	case ELCameraModeBlendFunction::Linear:
		BlendWeight = BlendAlpha;
		break;

	case ELCameraModeBlendFunction::EaseIn:
		BlendWeight = FMath::InterpEaseIn(0.0f, 1.0f, BlendAlpha, Exponent);
		break;

	case ELCameraModeBlendFunction::EaseOut:
		BlendWeight = FMath::InterpEaseOut(0.0f, 1.0f, BlendAlpha, Exponent);
		break;

	case ELCameraModeBlendFunction::EaseInOut:
		BlendWeight = FMath::InterpEaseInOut(0.0f, 1.0f, BlendAlpha, Exponent);
		break;

	default:
		checkf(false, TEXT("UpdateBlending: Invalid BlendFunction [%d]\n"), (uint8)BlendFunction);
		break;
	}
}

ULCameraModeStack::ULCameraModeStack(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer), bIsActive(true)
{
}

void ULCameraModeStack::PushCameraMode(TSubclassOf<ULCameraMode> CameraModeClass)
{
	if (!CameraModeClass)
	{
		return;
	}

	ULCameraMode* CameraMode = GetCameraModeInstance(CameraModeClass);
	check(CameraMode);

	int32 StackSize = CameraModeStack.Num();

	if ((StackSize > 0) && (CameraModeStack[0] == CameraMode))
	{
		//Stack인데 0번이 최신으로 로직이 돌아감.
		//제일 최신에 들어온 모드가 동일하다면 무시
		// Already top of stack.
		return;
	}

	// See if it's already in the stack and remove it.
	// Figure out how much it was contributing to the stack.
	// ExistingStackContribution값은 위에서 아래로 최종 BlendWeight를 계산하기 위해 초기값 1.0으로 설정
	int32 ExistingStackIndex = INDEX_NONE;
	float ExistingStackContribution = 1.0f;

	//누적 확률 통계
	/** 
	*	BlendWeight   |  ExistingStackContribution   |   ExistingStackContribution(accumulated)
	*	0.1f          |  1.0f * 0.1f = 0.1f          |   (1.0f - 0.1f) = 0.09f
	*   0.3f		  |  0.9f * 0.3f = 0.27f         |   (1.0f - 0.3f) * 0.9f = 0.63f
	*   0.6f		  |  0.63f * 0.6f = 0.378f       |   (1.0f - 0.6f) * 0.63f = 0.252f
	*   1.0f		  |  0.252f * 1.0f = 0.252f      |   (1.0f - 1.0f) * 0.252f = 0.0f
	*					 0.1f + 0.27f + 0.378f + 0.252f = 1.0f!
	*/

	for (int32 StackIndex = 0; StackIndex < StackSize; ++StackIndex)
	{
		if (CameraModeStack[StackIndex] == CameraMode)
		{
			ExistingStackIndex = StackIndex;
			ExistingStackContribution *= CameraMode->GetBlendWeight();
			break;
		}
		else
		{
			ExistingStackContribution *= (1.0f - CameraModeStack[StackIndex]->GetBlendWeight());
		}
	}

	if (ExistingStackIndex != INDEX_NONE)
	{
		//Camera Mode [0]A [1]B [2]C 상태에서
		//B가 들어왔다면 [0]A [1]C로 만들어준다.
		CameraModeStack.RemoveAt(ExistingStackIndex);
		StackSize--;
	}
	else
	{
		//만약 새로 들어온 CameraMode가 이미 Stack에 없었다면
		//새로 들어온 CameraMode가 블렌딩에 기여하지 않았던 것으로 간주하여
		//ExistingStackContribution을 0으로 초기화한다.
		ExistingStackContribution = 0.0f;
	}

	// Decide what initial weight to start with.
	const bool bShouldBlend = ((CameraMode->GetBlendTime() > 0.0f) && (StackSize > 0));
	const float BlendWeight = (bShouldBlend ? ExistingStackContribution : 1.0f);

	CameraMode->SetBlendWeight(BlendWeight);

	// Add new entry to top of stack.
	// 새로 들어온 CameraMode를 0번에 넣는다.
	CameraModeStack.Insert(CameraMode, 0);

	// Make sure stack bottom is always weighted 100%.
	// 가장 밑에 있는 CameraMode는 항상 100%의 가중치를 가지도록 한다.
	CameraModeStack.Last()->SetBlendWeight(1.0f);

}

bool ULCameraModeStack::EvaluateStack(float DeltaTime, FLCameraModeView& OutCameraModeView)
{
	if (!bIsActive)
	{
		return false;
	}

	//Top -> Bottom [0 -> N]까지 순차적으로 Stack에 있는 CameraMode를 업데이트한다.
	UpdateStack(DeltaTime);

	//Bottom -> top [N -> 0]까지 순차적으로 Stack에 있는 CameraMode를 블렌딩한다.
	BlendStack(OutCameraModeView);

	return true;
}

ULCameraMode* ULCameraModeStack::GetCameraModeInstance(TSubclassOf<ULCameraMode> CameraModeClass)
{
	check(CameraModeClass);

	// First see if we already created one.
	// Caching 된게 있는지 찾는다. 최적화 기법 중 하나
	for (ULCameraMode* CameraMode : CameraModeInstances)
	{
		if ((CameraMode != nullptr) && (CameraMode->GetClass() == CameraModeClass))
		{
			return CameraMode;
		}
	}

	// Not found, so we need to create it.
	// CameraModeInstances에 캐싱된게 없다면 새로 생성한다. 이때 outer주목
	// ULCameraModeStack는 LCameraComponent에서 생성함. 즉 Outer가 LCameraComponent.
	// 생성된 CameraMode에서도 Pawn에 접근하기 쉽도록 Outer를 LCameraComponent로 설정.
	ULCameraMode* NewCameraMode = NewObject<ULCameraMode>(GetOuter(), CameraModeClass, NAME_None, RF_NoFlags);
	check(NewCameraMode);

	CameraModeInstances.Add(NewCameraMode);

	return NewCameraMode;
}

void ULCameraModeStack::UpdateStack(float DeltaTime)
{
	const int32 StackSize = CameraModeStack.Num();
	if (StackSize <= 0)
	{
		return;
	}

	int32 RemoveCount = 0;
	int32 RemoveIndex = INDEX_NONE;

	//최신 데이터부터 업데이트 [0 -> N]
	for (int32 StackIndex = 0; StackIndex < StackSize; ++StackIndex)
	{
		ULCameraMode* CameraMode = CameraModeStack[StackIndex];
		check(CameraMode);

		CameraMode->UpdateCameraMode(DeltaTime);

		if (CameraMode->GetBlendWeight() >= 1.0f)
		{
			// Everything below this mode is now irrelevant and can be removed.
			// BlendWeight가 1이상이더라도 CameraModeStack에는 1개 이상의 CameraMode이 존재해야 한다.
			// 따라서 1개 이상의 CameraMode가 존재할 때 BlendWeight가 1이상이면 그 다음에 해당하는 CameraMode를 제외한 나머지는 모두 제거한다.
			RemoveIndex = (StackIndex + 1);
			RemoveCount = (StackSize - RemoveIndex);
			break;
		}
	}

	if (RemoveCount > 0)
	{
		//이것 때문에 PushCameraMode에서 0번에 넣는 것인가.
		//CameraMode가 새로 들어올 때 복잡도가 N이긴 하지만
		//Remove 시에는 간편.
		//사라질 데이터가 많다고 했을 때, CameraMode가 엄청 많지 않다는 전제하에선 이게 더 효율적일 수도 있음.
		CameraModeStack.RemoveAt(RemoveIndex, RemoveCount);
	}
}

void ULCameraModeStack::BlendStack(FLCameraModeView& OutCameraModeView) const
{
	const int32 StackSize = CameraModeStack.Num();
	if (StackSize <= 0)
	{
		return;
	}

	// Start at the bottom and blend up the stack
	// 맨 마지막 CameraMode부터 시작
	const ULCameraMode* CameraMode = CameraModeStack[StackSize - 1];
	check(CameraMode);

	//맨 마지막 CameraMode의 View를 가져온다.
	OutCameraModeView = CameraMode->GetCameraModeView();

	//[N->0] 순서로 블렌딩한다.
	for (int32 StackIndex = (StackSize - 2); StackIndex >= 0; --StackIndex)
	{
		CameraMode = CameraModeStack[StackIndex];
		check(CameraMode);

		OutCameraModeView.Blend(CameraMode->GetCameraModeView(), CameraMode->GetBlendWeight());
	}
}
