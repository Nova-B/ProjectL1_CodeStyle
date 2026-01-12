// Fill out your copyright notice in the Description page of Project Settings.


#include "LPawnExtensionComponent.h"
#include "LGameplayTags.h"
#include "Components/GameFrameworkComponentDelegates.h"
#include "Components/GameFrameworkComponentManager.h"
#include "Character/LPawnData.h"

#include "AbilitySystem/LAbilitySystemComponent.h"

#include "LLogChannels.h"

const FName ULPawnExtensionComponent::NAME_ActorFeatureName(TEXT("PawnExtension"));

ULPawnExtensionComponent::ULPawnExtensionComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	//Disable Tick! -> IGameFrameworkInitStateInterface 이벤트 방식 사용
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.bCanEverTick = false;
}

bool ULPawnExtensionComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
	check(Manager);

	APawn* Pawn = GetPawn<APawn>();
	if (!CurrentState.IsValid() && DesiredState == LGameplayTags::InitState_Spawned)
	{
		//ULGameInstance::Init()을 보면 첫 번째 상태는 none이므로 CurrentState !IsValid로 체크한다
		// As long as we are on a valid pawn, we count as spawned
		if (Pawn)
		{
			return true;
		}
	}
	if (CurrentState == LGameplayTags::InitState_Spawned && DesiredState == LGameplayTags::InitState_DataAvailable)
	{
		// 어디선가 PawnData를 설정해준다.
		// ALGameModeBase::SpawnDefaultPawnAtTransform_Implementation
		if (!PawnData)
		{
			return false;
		}

		const bool bHasAuthority = Pawn->HasAuthority();
		const bool bIsLocallyControlled = Pawn->IsLocallyControlled();

		if (bHasAuthority || bIsLocallyControlled)
		{
			// Check for being possessed by a controller.
			if (!GetController<AController>())
			{
				return false;
			}
		}

		return true;
	}
	else if (CurrentState == LGameplayTags::InitState_DataAvailable && DesiredState == LGameplayTags::InitState_DataInitialized)
	{
		// Transition to initialize if all features have their data available
		// 등록된 모든 컴포넌트의 InitState_DataAvailable 상태를 확인한다 - PawnExtensionComponent의 핵심적인 역할을 가능하게 함
		return Manager->HaveAllFeaturesReachedInitState(Pawn, LGameplayTags::InitState_DataAvailable);
	}
	else if (CurrentState == LGameplayTags::InitState_DataInitialized && DesiredState == LGameplayTags::InitState_GameplayReady)
	{
		return true;
	}

	return false;
}

void ULPawnExtensionComponent::HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState)
{
	if (DesiredState == LGameplayTags::InitState_DataInitialized)
	{
		// This is currently all handled by other components listening to this state change
		//InitState 상태가 변경되면 데이터를 handling 하는 곳으로
		//PawnExtensionComponent은 관리만 하고 실질적인 처리는 다른 컴포넌트에서 각자 한다.
	}
}

void ULPawnExtensionComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
	// If another feature is now in DataAvailable, see if we should transition to DataInitialized
	if (Params.FeatureName != NAME_ActorFeatureName)
	{
		if (Params.FeatureState == LGameplayTags::InitState_DataAvailable)
		{
			CheckDefaultInitialization();
		}
	}
}

void ULPawnExtensionComponent::CheckDefaultInitialization()
{
	// Before checking our progress, try progressing any other features we might depend on
	//GetAllFeatureImplementers에서 FeatureName을 넣어 자기 자신을 제외한 다른 컴포넌트를 Implementer에 Add한 후 CheckDefaultInitialization()를 호출한다.
	//이런 로직 덕분에 ULPawnExtensionComponent에 대한 의존성이 줄어든다.
	//ULPawnExtensionComponent가 몇 개의 컴포넌트를 초기화하는지 알 필요가 없다.
	CheckDefaultInitializationForImplementers();

	//만들어서 넘겨줘야 하는 점은 귀찮네. ContinueInitStateChain() 내에서 설정할 수 없나?
	static const TArray<FGameplayTag> StateChain = { LGameplayTags::InitState_Spawned, LGameplayTags::InitState_DataAvailable, LGameplayTags::InitState_DataInitialized, LGameplayTags::InitState_GameplayReady };

	// This will try to progress from spawned (which is only set in BeginPlay) through the data initialization stages until it gets to gameplay ready
	// 설정한 Chain에 맞추어 CanChangeInitState()를 호출하며 가능한 state까지 while 문으로 Chain 개수 만큼 시도한다.
	ContinueInitStateChain(StateChain);
}

void ULPawnExtensionComponent::SetPawnData(const ULPawnData* InPawnData)
{
	check(InPawnData);

	APawn* Pawn = GetPawnChecked<APawn>();

	/*if (Pawn->GetLocalRole() != ROLE_Authority)
	{
		return;
	}*/

	if (PawnData)
	{
		UE_LOG(LCustom, Error, TEXT("Trying to set PawnData [%s] on pawn [%s] that already has valid PawnData [%s]."), *GetNameSafe(InPawnData), *GetNameSafe(Pawn), *GetNameSafe(PawnData));
		return;
	}

	PawnData = InPawnData;

	//Pawn->ForceNetUpdate();

	//ALGameModeBase::SpawnDefaultPawnAtTransform_Implementation에서 데이터 세팅해주면
	//InitState_DataAvailable로 변경되고 Init
	CheckDefaultInitialization();
}

void ULPawnExtensionComponent::InitializeAbilitySystem(ULAbilitySystemComponent* InASC, AActor* InOwnerActor)
{
	check(InASC);
	check(InOwnerActor);

	if (AbilitySystemComponent == InASC)
	{
		// The ability system component hasn't changed.
		return;
	}

	if (AbilitySystemComponent)
	{
		// Clean up the old ability system component.
		UninitializeAbilitySystem();
	}

	//ULPawnExtensionComponent에서 InitializeAbilitySystem를 하면
	//InitAbilityActorInfo에 필요한 Pawn을 GetOwner로 가져올 수 있기 때문에 ULPawnExtensionComponent에서 호출
	APawn* Pawn = GetPawnChecked<APawn>();
	AActor* ExisitingAvater = InASC->GetAvatarActor();
	check(!ExisitingAvater);//PlayerState 초기화 시 nullptr로 세팅되었음

	AbilitySystemComponent = InASC;
	AbilitySystemComponent->InitAbilityActorInfo(InOwnerActor, Pawn);
}

void ULPawnExtensionComponent::UninitializeAbilitySystem()
{
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}

	AbilitySystemComponent = nullptr;
}

void ULPawnExtensionComponent::SetupPlayerInputComponent()
{
	//Herocomponent와 ExtensionComponent InitState_DataInitialized를 보면
	//각각 PlayerState와 Controller가 있어야 하는데
	//ACharacter::SetupPlayerInputComponent가 Controller의 possess함수 호출이후 호출되므로
	//이 때 다시 한 번 InitState Update를 체크해준다.
	CheckDefaultInitialization();
}

void ULPawnExtensionComponent::OnRegister()
{
	Super::OnRegister();

	const APawn* Pawn = GetPawn<APawn>();
	//Component는 OnRegister 단계에서 Pawn에 부착된다
	ensureAlwaysMsgf((Pawn != nullptr), TEXT("LyraPawnExtensionComponent on [%s] can only be added to Pawn actors."), *GetNameSafe(GetOwner()));

	//ExtensionComponent는 Pawn에 하나만 존재해야 한다.
	TArray<UActorComponent*> PawnExtensionComponents;
	Pawn->GetComponents(ULPawnExtensionComponent::StaticClass(), PawnExtensionComponents);
	ensureAlwaysMsgf((PawnExtensionComponents.Num() == 1), TEXT("Only one LyraPawnExtensionComponent should exist on [%s]."), *GetNameSafe(GetOwner()));

	// Register with the init state system early, this will only work if this is a game world
	// 내부에서 FeatureName을 사용하여 CDO의 각 인스턴스의 컴포넌트를 등록하므로 구분할 수 있는 GetFeatureName()이 필요
	// FindOrAddActorData 함수 내부의 FObjectKey는 CDO의 인스턴스를 메모리 주소와 고유 ID를 합쳐서 만든 Key값으로 저장하고 가져온다
	RegisterInitStateFeature();

	UGameFrameworkComponentManager* Manager = UGameFrameworkComponentManager::GetForActor(GetOwningActor());
}

void ULPawnExtensionComponent::BeginPlay()
{
	Super::BeginPlay();

	// Listen for changes to all features
	// OwningActor에 등록된 모든 Feature 컴포넌트(Name_none)의 모든 상태변화(FGameplayTag)에 대해 OnActorInitStateChanged를 호출하겠다.
	BindOnActorInitStateChanged(NAME_None, FGameplayTag(), false);

	// Notifies state manager that we have spawned, then try rest of default initialization
	// TryeToChangeInitState에서 InitState_Spawned 상태로 변환 시도
	// 1. CanChangeInitState()에서 조건을 만족하면
	// 2. HandleChangeInitState()에서 상태를 변경하고
	// 3. BindOnActorInitStateChanged()를 통해 Bind된 Delegate를 조건에 맞게 호출
	// ULPawnExtensionComponent에서는 등록된 모든 컴포넌트의 모든 상태변화에 대해 OnActorInitStateChanged를 호출.
	ensure(TryToChangeInitState(LGameplayTags::InitState_Spawned));

	//Force Update Init State
	//내부 CheckDefaultInitializationForImplementers함수를 보면
	//Actor에 등록된 모든 Feature 컴포넌트의 CheckDefaultInitialization()를 호출한다.
	//GetAllFeatureImplementers에서 FeatureName을 넣어 자기 자신을 제외한 다른 컴포넌트를 Implementer에 Add한 후 CheckDefaultInitialization()를 호출한다.
	CheckDefaultInitialization();
}

void ULPawnExtensionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterInitStateFeature();

	Super::EndPlay(EndPlayReason);
}
