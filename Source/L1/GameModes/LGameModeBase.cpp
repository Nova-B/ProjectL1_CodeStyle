#include "LGameModeBase.h"
#include "LGameState.h"
#include "LExperienceManagerComponent.h"
#include "Player/LPlayerController.h"
#include "Player/LPlayerState.h"
#include "Character/LCharacter.h"
#include "GameModes/LExperienceDefinition.h"
#include "System/LAssetManager.h"
#include "LLogChannels.h"
#include "Character/LPawnData.h"
#include "Character/LPawnExtensionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UI/LHUD.h"


ALGameModeBase::ALGameModeBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	GameStateClass = ALGameState::StaticClass();
	PlayerControllerClass = ALPlayerController::StaticClass();
	PlayerStateClass = ALPlayerState::StaticClass();
	DefaultPawnClass = ALCharacter::StaticClass();
	HUDClass = ALHUD::StaticClass();
}

const ULPawnData* ALGameModeBase::GetPawnDataForController(const AController* InController) const
{
	//1. 통일성 - 게임 모드에서 플레이어 상태를 찾아서 PawnData를 불러오는 방식
	//심지어 PlayerState에서도 PawnData를 가져올 때 ALGameModeBase::GetPawnDataForController를 호출한다.
	//PawnData를 가져오는 방식을 통일하면 문제가 있을 시 이 함수만 수정하면 된다.
	
	//2. 안정성
	//ALPlayerState가 없을 시 Experience 로딩여부, Pawndata caching 여부를 체크하여 PawnData를 가져온다.

	// See if pawn data is already set on the player state
	if (InController != nullptr)
	{
		if (const ALPlayerState* LPlayerState = InController->GetPlayerState<ALPlayerState>())
		{
			if (const ULPawnData* PawnData = LPlayerState->GetPawnData<ULPawnData>())
			{
				return PawnData;
			}
		}
	}

	// If not, fall back to the the default for the current experience
	check(GameState);
	ULExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULExperienceManagerComponent>();
	check(ExperienceComponent);

	if (ExperienceComponent->IsExperienceLoaded())
	{
		const ULExperienceDefinition* Experience = ExperienceComponent->GetCurrentExperienceChecked();
		if (Experience->DefaultPawnData != nullptr)
		{
			return Experience->DefaultPawnData;
		}
	}

	// Experience not loaded yet, so there is no pawn data to be had
	return nullptr;
}

void ALGameModeBase::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	//게임 매우 초반이므로 GameState도 안 만들어진 상태
	//당연히 StateComponent인 ExperienceManagerComponent도 없음
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::HandleMatchAssignmentIfNotExpectingOne);
}

void ALGameModeBase::InitGameState()
{
	Super::InitGameState();

	// Listen for the experience load to complete	
	//InitGameState에서는 GameState가 만들어진 상태이므로 ExperienceManagerComponent를 찾아서 이벤트를 등록할 수 있음
	ULExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULExperienceManagerComponent>();
	check(ExperienceComponent);
	ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnLExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

UClass* ALGameModeBase::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (const ULPawnData* PawnData = GetPawnDataForController(InController))
	{
		if (PawnData->PawnClass)
		{
			return PawnData->PawnClass;
		}
	}

	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

void ALGameModeBase::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
	// Delay starting new players until the experience has been loaded
	// (players who log in prior to that will be started by OnExperienceLoaded)
	if (IsExperienceLoaded())
	{
		//Experience가 로딩이 끝난뒤 PawnData의 PawnClass를 참조하여 Pawn을 생성할 것.
		//기존 엔진 구조를 잘 이용하는 것 같음.
		Super::HandleStartingNewPlayer_Implementation(NewPlayer);
	}
}

APawn* ALGameModeBase::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
	//Super::SpawnDefaultPawnAtTransform_Implementation(NewPlayer, SpawnTransform);

	FActorSpawnParameters SpawnInfo;
	SpawnInfo.Instigator = GetInstigator();
	SpawnInfo.ObjectFlags |= RF_Transient;	// Never save the default player pawns into a map.
	SpawnInfo.bDeferConstruction = true;

	//Super::SpawnDefaultPawnAtTransform_Implementation 로직 참고하여 작성했으므로 Super를 호출하지 않음.
	if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
	{
		if (APawn* SpawnedPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo))
		{
			if (ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(SpawnedPawn))
			{
				if (const ULPawnData* PawnData = GetPawnDataForController(NewPlayer))
				{
					PawnExtComp->SetPawnData(PawnData);
				}
				else
				{
					UE_LOG(LCustom, Error, TEXT("Game mode was unable to set PawnData on the spawned pawn [%s]."), *GetNameSafe(SpawnedPawn));
				}
			}

			SpawnedPawn->FinishSpawning(SpawnTransform);

			return SpawnedPawn;
		}
		else
		{
			UE_LOG(LCustom, Error, TEXT("Game mode was unable to spawn Pawn of class [%s] at [%s]."), *GetNameSafe(PawnClass), *SpawnTransform.ToHumanReadableString());
		}
	}
	else
	{
		UE_LOG(LCustom, Error, TEXT("Game mode was unable to spawn Pawn due to NULL pawn class."));
	}


	return nullptr;
}

void ALGameModeBase::OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource)
{
	if (ExperienceId.IsValid())
	{
		UE_LOG(LCustom, Log, TEXT("Identified experience %s (Source: %s)"), *ExperienceId.ToString(), *ExperienceIdSource);

		ULExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULExperienceManagerComponent>();
		check(ExperienceComponent);
		ExperienceComponent->SetCurrentExperience(ExperienceId);
	}
	else
	{
		UE_LOG(LCustom, Error, TEXT("Failed to identify experience, loading screen will stay up forever"));
	}
}

void ALGameModeBase::HandleMatchAssignmentIfNotExpectingOne()
{
	FPrimaryAssetId ExperienceId;
	FString ExperienceIdSource;

	if (!ExperienceId.IsValid() && UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
	{
		//CommonUser에서 보내주는 URL과 함께 Args로 보낸 정보가 OptionsString에 저장됨.
		const FString ExperienceFromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
		ExperienceId = FPrimaryAssetId(FPrimaryAssetType(ULExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromOptions));
		ExperienceIdSource = TEXT("OptionsString");
	}

	if (!ExperienceId.IsValid())
	{
		//if (TryDedicatedServerLogin())
		//{
		//	// This will start to host as a dedicated server
		//	return;
		//}

		//@TODO: Pull this from a config setting or something
		ExperienceId = FPrimaryAssetId(FPrimaryAssetType("LExperienceDefinition"), FName("B_LDefaultExperience"));
		ExperienceIdSource = TEXT("Default");
	}

	OnMatchAssignmentGiven(ExperienceId, ExperienceIdSource);
}

void ALGameModeBase::OnExperienceLoaded(const ULExperienceDefinition* CurrentExperience)
{
	// Spawn any players that are already attached
	//@TODO: Here we're handling only *player* controllers, but in GetDefaultPawnClassForController_Implementation we skipped all controllers
	// GetDefaultPawnClassForController_Implementation might only be getting called for players anyways
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		APlayerController* PC = Cast<APlayerController>(*Iterator);
		if ((PC != nullptr) && (PC->GetPawn() == nullptr))
		{
			if (PlayerCanRestart(PC))
			{	
				//엔진 초반에 HandleStartingNewPlayer_Implementation에서 
				//IsExperienceLoaded()가 false이므로 HandleStartingNewPlayer_Implementation에서는 실행되지 않았던 로직 재실행.
				RestartPlayer(PC);
			}
		}
	}
}

bool ALGameModeBase::IsExperienceLoaded() const
{
	check(GameState);
	ULExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<ULExperienceManagerComponent>();
	check(ExperienceComponent);

	return ExperienceComponent->IsExperienceLoaded();
}
