// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/LAbilitySet.h"
#include "Abilities/LGameplayAbility.h"
#include "LAbilitySystemComponent.h"

#include "LLogChannels.h"

void FLAbilitySet_GrantedHandles::AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle)
{
	if (Handle.IsValid())
	{
		AbilitySpecHandles.Add(Handle);
	}
}

void FLAbilitySet_GrantedHandles::TakeFromAbilitySystem(ULAbilitySystemComponent* ASC)
{
	check(ASC);

	if (!ASC->IsOwnerActorAuthoritative())
	{
		UE_LOG(LCustom, Error, TEXT("FLAbilitySet_GrantedHandles::TakeFromAbilitySystem() is trying to remove abilities on a non-authoritative ability system component."));
		return;
	}

	for (const FGameplayAbilitySpecHandle& Handle : AbilitySpecHandles)
	{
		if (Handle.IsValid())
		{
			ASC->ClearAbility(Handle);
		}
	}

	AbilitySpecHandles.Reset();

}

ULAbilitySet::ULAbilitySet(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void ULAbilitySet::GiveToAbilitySystem(ULAbilitySystemComponent* ASC, FLAbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject) const
{
	check(ASC);

	if (!ASC->IsOwnerActorAuthoritative())
	{
		UE_LOG(LCustom, Error, TEXT("AbilitySet [%s] is trying to grant abilities on a non-authoritative ability system component."), *GetNameSafe(this));
		return;
	}

	// Grant the gameplay abilities.
	for (int32 AbilityIndex = 0; AbilityIndex < GrantedGameplayAbilities.Num(); ++AbilityIndex)
	{
		const FLAbilitySet_GameplayAbility& AbilityToGrant = GrantedGameplayAbilities[AbilityIndex];

		if (!IsValid(AbilityToGrant.Ability))
		{
			UE_LOG(LCustom, Error, TEXT("GrantedGameplayAbilities[%d] on ability set [%s] is not valid."), AbilityIndex, *GetNameSafe(this));
			continue;
		}

		//GiveAbility() 내부를 보면 EGameplayAbilityInstancingPolicy::InstancedPerActor를 볼 수 있다.
		//UObject는 GC의 대상인데, Unreal GC는 가벼운 편이지만, GC 자체는 무거운 작업일 수 밖에 없다.
		//NonInstanced -> CDO로만 사용, GC의 대상이 안되는 장점이 있지만, 데이터를 액터별로 변경할 수 없다.
		//InstancedPerActor -> 액터별로 데이터를 변경할 수 있지만, GC의 대상이 된다.
		//InstancedPerExecution -> 스킬 사용할 때마다 생성. GC의 대상이 된다. 제일 무겁다
		//여기서는 제일 기본 CDO로 사용한다
		ULGameplayAbility* AbilityCDO = AbilityToGrant.Ability->GetDefaultObject<ULGameplayAbility>();

		//굳이 FGameplayAbilitySpec로 저장하는 이유는 GiveAbility()에서 ActivatableAbilities에 추가되는데 내부에 FGameplayAbilitySpec의 배열을 들고 있음
		//흥미로운 점은 Handle이다. ActivatableAbilities를 저장할 때 보면 배열을 사용하는데, Handle 값이 배열의 인덱스로 사용된다.
		//스킬을 사용하는 경우가 많은데 탐색에 걸리는 시간을 줄이기 위해 배열의 인덱스로 사용하도록 최적화했다.
		FGameplayAbilitySpec AbilitySpec(AbilityCDO, AbilityToGrant.AbilityLevel);
		AbilitySpec.SourceObject = SourceObject;
		//Ability와 특정 Tag와 Binding이 이미 구현되어 있음 GiveAbility
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilityToGrant.InputTag);

		//Instance끼리 비교하는 것보다 Handle(int)값을 비교하는 편이 빠르다
		//Skill이 굉장히 많이 사용될텐데 그때마다 비용이 많이 드는 방법보다 Handle값을 활용해 array에 접근하는 편이 빠르다
		const FGameplayAbilitySpecHandle AbilitySpecHandle = ASC->GiveAbility(AbilitySpec);

		if (OutGrantedHandles)
		{
			//능력 여러개를 저장하기 위한 용도
			//지울 필요가 있을 때 부여된 능력을 확인하는 용도로도 사용
			OutGrantedHandles->AddAbilitySpecHandle(AbilitySpecHandle);
		}
	}
}

