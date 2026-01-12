// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncAction_ExperienceReady.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameModes/LExperienceManagerComponent.h"
#include "TimerManager.h"

UAsyncAction_ExperienceReady::UAsyncAction_ExperienceReady(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

UAsyncAction_ExperienceReady* UAsyncAction_ExperienceReady::WaitForExperienceReady(UObject* WorldContextObject)
{
	UAsyncAction_ExperienceReady* Action = nullptr;

	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		Action = NewObject<UAsyncAction_ExperienceReady>();
		Action->WorldPtr = World;
		Action->RegisterWithGameInstance(World);
	}

	return Action;
}

void UAsyncAction_ExperienceReady::Activate()
{
	if (UWorld* World = WorldPtr.Get())
	{
		if (AGameStateBase* GameState = World->GetGameState())
		{
			//이미 GameState가 존재하면 바로 Step2로 넘어감
			Step2_ListenToExperienceLoading(GameState);
		}
		else
		{
			// GameState가 생성되기 전까지 대기
			World->GameStateSetEvent.AddUObject(this, &ThisClass::Step1_HandleGameStateSet);
		}
	}
	else
	{
		// No world so we'll never finish naturally
		// AsyncAction 대상이었던 World가 Valid하지 않으므로 제거 진행
		// 코드를 내려가보면 GameInstance에서 레퍼런스 대상을 제거시킴
		// UAsyncAction나 BP의 캐싱 위치가 GameInstance이다.
		SetReadyToDestroy();
	}
}

void UAsyncAction_ExperienceReady::Step1_HandleGameStateSet(AGameStateBase* GameState)
{
	if (UWorld* World = WorldPtr.Get())
	{
		World->GameStateSetEvent.RemoveAll(this);
	}

	Step2_ListenToExperienceLoading(GameState);
}

void UAsyncAction_ExperienceReady::Step2_ListenToExperienceLoading(AGameStateBase* GameState)
{
	check(GameState);
	ULExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULExperienceManagerComponent>();
	check(ExperienceComponent);

	if (ExperienceComponent->IsExperienceLoaded())
	{
		UWorld* World = GameState->GetWorld();
		check(World);

		//왜 ExperienceLoading이 끝났는데 한 틱 뒤에 브로드캐스트를 하는가?
		//현재 로직에서는 Inventory 장착 쪽에서 문제가 발생한다.
		// Shooter Mannequin을 보면 Possess되는 순간에 이 액션을 호출하는데
		//Character의 Mesh가 설정되는 순간이 LControllerComponent_CharacterParts의 OnPossessPawnChanged에서 발생함.
		//아이템을 설정하는 순간 AnimLayer가 설정되어야 하므로 Mesh가 설정된 이후에 동작해야 한다.
		//하지만 AController::Possess를 보면 맨 마지막 부분에서 OnPossessPawnChanged의 델리게이트를 호출한다는 것을 알 수 있다
		//Possess와 관련된 어떤 것을 사용하던(PossessedBy 등등_ OnPossessPawnChanged가 호출되는 순간이 무조건 가장 마지막이다.
		//그래서 한 틱 뒤에 브로드캐스트를 하는 것이다.
		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ThisClass::Step4_BroadcastReady));
	}
	else
	{
		ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::Step3_HandleExperienceLoaded));
	}
}

void UAsyncAction_ExperienceReady::Step3_HandleExperienceLoaded(const ULExperienceDefinition* CurrentExperience)
{
	//현재 여기서 할 일이 없음
	Step4_BroadcastReady();
}

void UAsyncAction_ExperienceReady::Step4_BroadcastReady()
{
	OnReady.Broadcast();

	//RegisterWithGameInstance에서 등록된 레퍼런스를 제거하면 유일하게 카운팅되었던 것이 사라지며 GC대상이 됨
	SetReadyToDestroy();
}
