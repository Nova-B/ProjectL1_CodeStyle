// Fill out your copyright notice in the Description page of Project Settings.


#include "LPlayerState.h"
#include "GameModes/LGameModeBase.h"
#include "GameModes/LExperienceManagerComponent.h"
#include "Player/LPlayerController.h"

#include "AbilitySystem/LAbilitySystemComponent.h"
#include "AbilitySystem/LAbilitySet.h"
#include "Character/LPawnData.h"

//AttributeSet
#include "AbilitySystem/Attributes/LHealthSet.h"
#include "AbilitySystem/Attributes/LCombatSet.h"

ALPlayerState::ALPlayerState(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	AbilitySystemComponent = ObjectInitializer.CreateDefaultSubobject<ULAbilitySystemComponent>(this, TEXT("AbilitySystemComponent"));

	//AttributeSet은 AbilitySystemComponent의 Outer에서 가져오는 로직으로 되어 있기 때문에
	//여기서 AttributeSet을 생성해야 한다.
	HealthSet = CreateDefaultSubobject<ULHealthSet>(TEXT("HealthSet"));
	CombatSet = CreateDefaultSubobject<ULCombatSet>(TEXT("CombatSet"));
}

ALPlayerController* ALPlayerState::GetLPlayerController() const
{
	return Cast<ALPlayerController>(GetOwner());
}

void ALPlayerState::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	check(AbilitySystemComponent);
	//해당 시점이 극 초반이라 GetPawn이 null일 수 있음
	//추후 ExperiecneLoad 시점에 불리는 HeroComponent::HandleChangeInitState에서 세팅됨.

	//인자 1 소유자, 인자 2 Ability 부여 대상
	AbilitySystemComponent->InitAbilityActorInfo(this, GetPawn());

	UWorld* World = GetWorld();
	if (World && World->IsGameWorld() && World->GetNetMode() != NM_Client)
	{
		//PlayerState가 생성된 시점에는 GameState가 존재함.
		AGameStateBase* GameState = GetWorld()->GetGameState();
		check(GameState);
		ULExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULExperienceManagerComponent>();
		check(ExperienceComponent);
		ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
	}
}

void ALPlayerState::SetPawnData(const ULPawnData* InPawnData)
{
	check(InPawnData);

	PawnData = InPawnData;

	for (const ULAbilitySet* AbilitySet : PawnData->AbilitySets)
	{
		//PlayerState가 PawnData를 가지고 있는 것.(Ability 부여를 위해)
		if (AbilitySet)
		{
			//기본적으로 GiveAbility()라는 함수가 언리얼에 존재하지만
			//GiveToAbilitySystem 함수를 굳이 사용하는 이유(내부 주석 참고)
			AbilitySet->GiveToAbilitySystem(AbilitySystemComponent, nullptr);
		}
	}
}

void ALPlayerState::OnExperienceLoaded(const ULExperienceDefinition* CurrentExperience)
{
	if (ALGameModeBase* LGameMode = GetWorld()->GetAuthGameMode<ALGameModeBase>())
	{
		//내부적으로 보면 GameMode에서 다시 playerstate를 찾아 pawn data를 불러온다
		//현재 인자로 들어온 CurrentExperience에도 PawnData가 있는데...?
		if (const ULPawnData* NewPawnData = LGameMode->GetPawnDataForController(GetOwningController()))
		{
			SetPawnData(NewPawnData);
		}
	}
}
