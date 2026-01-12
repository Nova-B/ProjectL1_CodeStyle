// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/LAnimInstance.h"
#include "AbilitySystemGlobals.h"


ULAnimInstance::ULAnimInstance(const FObjectInitializer& ObjectInitializer)
{
}

void ULAnimInstance::InitializeWithAbilitySystem(UAbilitySystemComponent* ASC)
{
	check(ASC);
	// bool 변수를 GAS의 태그와 연동 -> bool 값이 계속해서 늘어나지 않아도 된다.
	GameplayTagPropertyMap.Initialize(this, ASC);
}

void ULAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	if (AActor* OwningActor = GetOwningActor())
	{
		if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwningActor))
		{
			//초기 시점이라 GAS가 초기화되지 않았을 수도 있다. -> ULAbilitySystemComponent::InitAbilityActorInfo 참고
			InitializeWithAbilitySystem(ASC);
		}
	}
}

void ULAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
}
