// Fill out your copyright notice in the Description page of Project Settings.


#include "LHeroComponent.h"
#include "LPawnExtensionComponent.h"
#include "LLogChannels.h"
#include "LGameplayTags.h"
#include "Player/LPlayerState.h"
#include "Player/LPlayerController.h"
#include "Misc/UObjectToken.h"
#include "Components/GameFrameworkComponentManager.h"
#include "Camera/LCameraMode.h"
#include "Camera/LCameraComponent.h"
#include "Character/LPawnData.h"
#include "Input/LMappableConfigPair.h"
#include "Input/LEnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "PlayerMappableInputConfig.h"
#include "AbilitySystem/LAbilitySystemComponent.h"
#include "GameFeatures/GameFeatureAction_AddInputContextMapping.h"
#include "UserSettings/EnhancedInputUserSettings.h"


const FName ULHeroComponent::NAME_ActorFeatureName(TEXT("Hero"));
const FName ULHeroComponent::NAME_BindInputsNow(TEXT("BindInputsNow"));

ULHeroComponent::ULHeroComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	//Disable Tick! -> IGameFrameworkInitStateInterface 이벤트 방식 사용
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.bCanEverTick = false;
}

bool ULHeroComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
	check(Manager);

	APawn* pawn = GetPawn<APawn>();

	if (!CurrentState.IsValid() && DesiredState == LGameplayTags::InitState_Spawned)
	{
		// As long as we have a real pawn, let us transition
		if (pawn)
		{
			return true;
		}
	}
	else if (CurrentState == LGameplayTags::InitState_Spawned && DesiredState == LGameplayTags::InitState_DataAvailable)
	{
		// The player state is required.
		if (!GetPlayerState<ALPlayerState>())
		{
			return false;
		}

		// If we're authority or autonomous, we need to wait for a controller with registered ownership of the player state.
		if (pawn->GetLocalRole() != ROLE_SimulatedProxy)
		{
			AController* controller = GetController<AController>();

			const bool bHasControllerPairedWithPS = (controller != nullptr) && \
				(controller->PlayerState != nullptr) && \
				(controller->PlayerState->GetOwner() == controller);

			if (!bHasControllerPairedWithPS)
			{
				return false;
			}
		}

		const bool bIsLocallyControlled = pawn->IsLocallyControlled();
		const bool bIsBot = pawn->IsBotControlled();

		if (bIsLocallyControlled && !bIsBot)
		{
			ALPlayerController* lplayerController = GetController<ALPlayerController>();

			// The input component and local player is required when locally controlled.
			if (!pawn->InputComponent || !lplayerController || !lplayerController->GetLocalPlayer())
			{
				return false;
			}
		}

		return true;
	}
	else if (CurrentState == LGameplayTags::InitState_DataAvailable && DesiredState == LGameplayTags::InitState_DataInitialized)
	{
		// Wait for player state and extension component
		ALPlayerState* lplayerState = GetPlayerState<ALPlayerState>();
		//ULPawnExtensionComponent가 InitState_DataInitialized 상태에 도달했는지만 확인
		return lplayerState && Manager->HasFeatureReachedInitState(pawn, ULPawnExtensionComponent::NAME_ActorFeatureName, LGameplayTags::InitState_DataInitialized);
	}
	else if (CurrentState == LGameplayTags::InitState_DataInitialized && DesiredState == LGameplayTags::InitState_GameplayReady)
	{
		// TODO add ability initialization checks?
		return true;
	}

	return false;
}

void ULHeroComponent::HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState)
{
	if (CurrentState == LGameplayTags::InitState_DataAvailable && DesiredState == LGameplayTags::InitState_DataInitialized)
	{
		APawn* Pawn = GetPawn<APawn>();
		ALPlayerState* LPS = GetPlayerState<ALPlayerState>();
		if (!ensure(Pawn && LPS))
		{
			return;
		}

		const ULPawnData* PawnData = nullptr;

		if (ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(Pawn))
		{
			//Tick으로 Pawn이 세팅되었는지 아닌지 계속 확인할 필요가 없다!
			//이 때는 Pawn과 PlayerState가 세팅되었다는 확신이 있기 때문
			PawnData = PawnExtComp->GetPawnData<ULPawnData>();

			// The player state holds the persistent data for this player (state that persists across deaths and multiple pawns).
			// The ability system component and attribute sets live on the player state.

			//ALPlayerState::PostInitializeComponents()에서 InitAbilityActorInfo 세팅했을 때 nullptr이었을 수 있으므로 한 번더 세팅
			//내부적으로 InitAbilityActorInfo이 호출됨.
			PawnExtComp->InitializeAbilitySystem(LPS->GetLAbilitySystemComponent(), LPS);
		}

		if (ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(Pawn))
		{
			PawnData = PawnExtComp->GetPawnData<ULPawnData>();
		}

		if (ALPlayerController* LPC = GetController<ALPlayerController>())
		{
			if (Pawn->InputComponent != nullptr)
			{
				InitializePlayerInput(Pawn->InputComponent);
			}
		}


		// Hook up the delegate for all pawns, in case we spectate later
		if (PawnData)
		{
			if (ULCameraComponent* CameraComponent = ULCameraComponent::FindCameraComponent(Pawn))
			{
				CameraComponent->DetermineCameraModeDelegate.BindUObject(this, &ThisClass::DetermineCameraMode);
			}
		}
	}
}

void ULHeroComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
	//ULPawnExtensionComponent가 InitState_DataInitialized 상태에 도달했으면 다음 상태로 진행
	if (Params.FeatureName == ULPawnExtensionComponent::NAME_ActorFeatureName)
	{
		if (Params.FeatureState == LGameplayTags::InitState_DataInitialized)
		{
			// If the extension component says all all other components are initialized, try to progress to next state
			CheckDefaultInitialization();
		}
	}
}

void ULHeroComponent::CheckDefaultInitialization()
{
	//ULPawnExtensionComponent와 다르게 CheckDefaultInitializationForImplementers를 호출하지 않음.

	static const TArray<FGameplayTag> StateChain = { LGameplayTags::InitState_Spawned, LGameplayTags::InitState_DataAvailable, LGameplayTags::InitState_DataInitialized, LGameplayTags::InitState_GameplayReady };

	// This will try to progress from spawned (which is only set in BeginPlay) through the data initialization stages until it gets to gameplay ready
	ContinueInitStateChain(StateChain);
}

void ULHeroComponent::OnRegister()
{
	Super::OnRegister();

	if (!GetPawn<APawn>())
	{
		UE_LOG(LCustom, Error, TEXT("[ULyraHeroComponent::OnRegister] This component has been added to a blueprint whose base class is not a Pawn. To use this component, it MUST be placed on a Pawn Blueprint."));

#if WITH_EDITOR
		if (GIsEditor)
		{
			static const FText Message = NSLOCTEXT("LyraHeroComponent", "NotOnPawnError", "has been added to a blueprint whose base class is not a Pawn. To use this component, it MUST be placed on a Pawn Blueprint. This will cause a crash if you PIE!");
			static const FName HeroMessageLogName = TEXT("LyraHeroComponent");

			FMessageLog(HeroMessageLogName).Error()
				->AddToken(FUObjectToken::Create(this, FText::FromString(GetNameSafe(this))))
				->AddToken(FTextToken::Create(Message));

			FMessageLog(HeroMessageLogName).Open();
		}
#endif
	}
	else
	{
		// Register with the init state system early, this will only work if this is a game world
		RegisterInitStateFeature();
	}
}

void ULHeroComponent::BeginPlay()
{
	Super::BeginPlay();

	// Listen for when the pawn extension component changes init state
	//PawnExtensionComponent의 상태가 어떤 것이든 변경될 때마다 OnActorInitStateChanged를 호출한다.
	BindOnActorInitStateChanged(ULPawnExtensionComponent::NAME_ActorFeatureName, FGameplayTag(), false);

	// Notifies that we are done spawning, then try the rest of initialization
	ensure(TryToChangeInitState(LGameplayTags::InitState_Spawned));
	CheckDefaultInitialization();
}

void ULHeroComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterInitStateFeature();

	Super::EndPlay(EndPlayReason);
}

void ULHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);

	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return;
	}

	const APlayerController* PC = GetController<APlayerController>();
	check(PC);

	//UEnhancedInputLocalPlayerSubsystem 가져오기 위함
	const ULocalPlayer* LP = PC->GetLocalPlayer();
	check(LP);

	UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(Subsystem);

	Subsystem->ClearAllMappings();

	if (const ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		if (const ULPawnData* PawnData = PawnExtComp->GetPawnData<ULPawnData>())
		{
			if (const ULInputConfig* InputConfig = PawnData->InputConfig)
			{
				for (const FInputMappingContextAndPriority& Mapping : DefaultInputMappings)
				{
					if (UInputMappingContext* IMC = Mapping.InputMapping.LoadSynchronous())
					{
						if (Mapping.bRegisterWithSettings)
						{
							if (UEnhancedInputUserSettings* Settings = Subsystem->GetUserSettings())
							{
								Settings->RegisterInputMappingContext(IMC);
							}

							FModifyContextOptions Options = {};
							Options.bIgnoreAllPressedKeysUntilRelease = false;
							// Actually add the config to the local player							
							Subsystem->AddMappingContext(IMC, Mapping.Priority, Options);
						}
					}
				}

				ULEnhancedInputComponent* LIC = Cast<ULEnhancedInputComponent>(PlayerInputComponent);
				if (ensureMsgf(LIC, TEXT("Unexpected Input Component class! The Gameplay Abilities will not be bound to their inputs. Change the input component to ULyraInputComponent or a subclass of it.")))
				{
					//GameAbility
					//GameAbility가 추가되도 하드코딩 영역이 없음
					TArray<uint32> BindHandles;
					LIC->BindAbilityActions(InputConfig, this, &ThisClass::Input_AbilityInputTagPressed, &ThisClass::Input_AbilityInputTagReleased, /*out*/ BindHandles);

					//Input Action
					LIC->BindNativeAction(InputConfig, LGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move, /*bLogIfNotFound=*/ false);
					LIC->BindNativeAction(InputConfig, LGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse, /*bLogIfNotFound=*/ false);
				}

			}
		}
	}

	//이벤트 호출 Reciever 현재 폰에만, 이벤트 이름은 NAME_BindInputsNow
	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(const_cast<APlayerController*>(PC), NAME_BindInputsNow);
}

void ULHeroComponent::Input_AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (const APawn* Pawn = GetPawn<APawn>())
	{
		if (const ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(Pawn))
		{
			if (ULAbilitySystemComponent* LASC = PawnExtComp->GetLAbilitySystemComponent())
			{
				LASC->AbilityInputTagPressed(InputTag);
			}
		}
	}
}

void ULHeroComponent::Input_AbilityInputTagReleased(FGameplayTag InputTag)
{
	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return;
	}

	if (const ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		if (ULAbilitySystemComponent* LASC = PawnExtComp->GetLAbilitySystemComponent())
		{
			LASC->AbilityInputTagReleased(InputTag);
		}
	}
}

void ULHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();
	AController* Controller = Pawn ? Pawn->GetController() : nullptr;

	if (Controller)
	{
		const FVector2D Value = InputActionValue.Get<FVector2D>();
		const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

		if (Value.X != 0.0f)
		{
			const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);
			Pawn->AddMovementInput(MovementDirection, Value.X);
		}

		if (Value.Y != 0.0f)
		{
			const FVector MovementDirection = MovementRotation.RotateVector(FVector::ForwardVector);
			Pawn->AddMovementInput(MovementDirection, Value.Y);
		}
	}
}

void ULHeroComponent::Input_LookMouse(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();

	if (!Pawn)
	{
		return;
	}

	const FVector2D Value = InputActionValue.Get<FVector2D>();

	if (Value.X != 0.0f)
	{
		Pawn->AddControllerYawInput(Value.X);
	}

	if (Value.Y != 0.0f)
	{
		Pawn->AddControllerPitchInput(-Value.Y);
	}
}

TSubclassOf<ULCameraMode> ULHeroComponent::DetermineCameraMode() const
{
	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return nullptr;
	}

	if (ULPawnExtensionComponent* PawnExtComp = ULPawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		if (const ULPawnData* PawnData = PawnExtComp->GetPawnData<ULPawnData>())
		{
			return PawnData->DefaultCameraMode;
		}
	}

	return nullptr;
}
