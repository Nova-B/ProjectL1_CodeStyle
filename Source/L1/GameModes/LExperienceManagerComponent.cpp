// Fill out your copyright notice in the Description page of Project Settings.


#include "LExperienceManagerComponent.h"
#include "LExperienceDefinition.h"
#include "System/LAssetManager.h"
#include "LExperienceActionSet.h"
#include "GameFeatureAction.h"
#include "GameFeaturesSubsystem.h"
#include "GameFeaturesSubsystemSettings.h"


ULExperienceManagerComponent::ULExperienceManagerComponent(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
}

void ULExperienceManagerComponent::SetCurrentExperience(FPrimaryAssetId ExperienceId)
{
	ULAssetManager& AssetManager = ULAssetManager::Get();
	FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(ExperienceId);
	// 동기 로드
	TSubclassOf<ULExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
	check(AssetClass);
	//왜 로딩하고 CDO로 다시 가져오는지 모르겠다. -> StartExperienceLoad 함수 주석 참고
	const ULExperienceDefinition* Experience = GetDefault<ULExperienceDefinition>(AssetClass);

	check(Experience != nullptr);
	check(CurrentExperience == nullptr);
	CurrentExperience = Experience;
	StartExperienceLoad();
}

void ULExperienceManagerComponent::CallOrRegister_OnExperienceLoaded(FOnLExperienceLoaded::FDelegate&& Delegate)
{
	if (IsExperienceLoaded())
	{
		//이미 로딩이 끝났다면 즉시 호출
		Delegate.ExecuteIfBound(CurrentExperience);
	}
	else
	{
		//로딩이 끝나면 호출
		//오른값 참조 복사 비용 낯추기 위해 MoveTemp 사용(모던 c++ 참조)
		OnExperienceLoaded.Add(MoveTemp(Delegate));
	}
}

const ULExperienceDefinition* ULExperienceManagerComponent::GetCurrentExperienceChecked() const
{
	check(LoadState == ELExperienceLoadState::Loaded);
	check(CurrentExperience != nullptr);
	return CurrentExperience;
}

bool ULExperienceManagerComponent::IsExperienceLoaded() const
{
	return (LoadState == ELExperienceLoadState::Loaded) && (CurrentExperience != nullptr);
}

void ULExperienceManagerComponent::StartExperienceLoad()
{
	check(CurrentExperience != nullptr);
	check(LoadState == ELExperienceLoadState::Unloaded);

	LoadState = ELExperienceLoadState::Loading;

	ULAssetManager& AssetManager = ULAssetManager::Get();

	TSet<FPrimaryAssetId> BundleAssetList;
	TSet<FSoftObjectPath> RawAssetList;

	// GetPrimaryAssetId()를 보면
	//1. ULExperienceDefinition의 CDO를 가져온 이유를 알 수 있다.
	//2. 왜 ULExperienceDefinition만 DataAsset이 아니라 BP형태로 만들었는지 알 수 있다.
	// GetPrimaryAssetId 내부를 보면 일단 CDO여야 if문 안으로 들어감.
	// 만약 DataAsset이면 id의 PrimaryAssetType로 DataAsset의 이름을 반환, BP이면 NativeClass를 처음 만날때까지 타고 올라가다가 이름 반환
	// 즉 BP로 만들어야 id의 PrimaryAssetType는 ULExperienceDefinition이 될수 있음. DataAsset이면 DataAsset이름 자체가 PrimaryAssetType이 되어 잘못 스캔됨.
	BundleAssetList.Add(CurrentExperience->GetPrimaryAssetId());

	//UGameFeatureAction_AddWidget::AddWidgets Push 메서드가 불리게 하기 위한 미션 1.
	//AssetManager에 ActionSet를 올리고 Scan 가능하도록 ShooterCore에서 설정
	for (const TObjectPtr<ULExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
		if (ActionSet != nullptr)
		{
			BundleAssetList.Add(ActionSet->GetPrimaryAssetId());
		}
	}

	// Load assets associated with the experience

	// 추후 원하는 에셋만 로드할 수 있는 Name List
	// ChangeBundleStateForPrimaryAssets
	TArray<FName> BundlesToLoad;

	//@TODO: Centralize this client/server stuff into the LAssetManager
	const ENetMode OwnerNetMode = GetOwner()->GetNetMode();
	const bool bLoadClient = GIsEditor || (OwnerNetMode != NM_DedicatedServer);
	const bool bLoadServer = GIsEditor || (OwnerNetMode != NM_Client);
	if (bLoadClient)
	{
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateClient);
		//TEXT("Client"));
	}
	if (bLoadServer)
	{
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateServer);
		//TEXT("Server"));
	}

	TSharedPtr<FStreamableHandle> BundleLoadHandle = nullptr;
	if (BundleAssetList.Num() > 0)
	{
		BundleLoadHandle = AssetManager.ChangeBundleStateForPrimaryAssets(
			BundleAssetList.Array(), 
			BundlesToLoad, 
			{}, 
			false, 
			FStreamableDelegate(), 
			FStreamableManager::AsyncLoadHighPriority);
	}

	TSharedPtr<FStreamableHandle> RawLoadHandle = nullptr;
	if (RawAssetList.Num() > 0)
	{
		RawLoadHandle = AssetManager.LoadAssetList(RawAssetList.Array(), FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority, TEXT("StartExperienceLoad()"));
	}

	// If both async loads are running, combine them
	TSharedPtr<FStreamableHandle> Handle = nullptr;
	if (BundleLoadHandle.IsValid() && RawLoadHandle.IsValid())
	{
		Handle = AssetManager.GetStreamableManager().CreateCombinedHandle({ BundleLoadHandle, RawLoadHandle });
	}
	else
	{
		Handle = BundleLoadHandle.IsValid() ? BundleLoadHandle : RawLoadHandle;
	}

	//비동기 로드
	FStreamableDelegate OnAssetsLoadedDelegate = FStreamableDelegate::CreateUObject(this, &ThisClass::OnExperienceLoadComplete);
	if (!Handle.IsValid() || Handle->HasLoadCompleted())
	{
		//만약 로딩이 바로 끝났으면 Bind 함수 즉시 호출
		// Assets were already loaded, call the delegate now
		FStreamableHandle::ExecuteDelegate(OnAssetsLoadedDelegate);
	}
	else
	{
		Handle->BindCompleteDelegate(OnAssetsLoadedDelegate);

		// If the load is cancelled, call the delegate 
		//드문 case지만 로딩이 취소되는 경우를 대비하여 취소 델리게이트 등록
		Handle->BindCancelDelegate(FStreamableDelegate::CreateLambda([OnAssetsLoadedDelegate]()
			{
				OnAssetsLoadedDelegate.ExecuteIfBound();
			}));
	}

}

void ULExperienceManagerComponent::OnExperienceLoadComplete()
{
	static int32 OnExperienceLoadComplete_FrameNumber = GFrameNumber;

	check(LoadState == ELExperienceLoadState::Loading);
	check(CurrentExperience != nullptr);

	// 이전에 활성화된 GameFeaturePlugin URL 초기화
	// find the URLs for our GameFeaturePlugins - filtering out dupes and ones that don't have a valid mapping
	GameFeaturePluginURLs.Reset();

	//람다식 정의
	auto CollectGameFeaturePluginURLs = [This = this](const UPrimaryDataAsset* Context, const TArray<FString>& FeaturePluginList)
		{
			for (const FString& PluginName : FeaturePluginList)
			{
				//GameFeature Subsystem은 EngineSubsystem이다
				FString PluginURL;
				//이름만 넣어주면 URL을 찾아준다
				if (UGameFeaturesSubsystem::Get().GetPluginURLByName(PluginName, /*out*/ PluginURL))
				{
					//GameFeaturePluginURLs에 활성화할 GameFeaturePlugin URL 추가
					This->GameFeaturePluginURLs.AddUnique(PluginURL);
				}
				else
				{
					ensureMsgf(false, TEXT("OnExperienceLoadComplete failed to find plugin URL from PluginName %s for experience %s - fix data, ignoring for this run"), *PluginName, *Context->GetPrimaryAssetId().ToString());
				}
			}
		};

	//람다식 호출
	//Experience에 있는 활성화 목록 가져오기
	CollectGameFeaturePluginURLs(CurrentExperience, CurrentExperience->GameFeaturesToEnable);

	// Load and activate the features	
	NumGameFeaturePluginsLoading = GameFeaturePluginURLs.Num();
	if (NumGameFeaturePluginsLoading > 0)
	{
		LoadState = ELExperienceLoadState::LoadingGameFeatures;
		for (const FString& PluginURL : GameFeaturePluginURLs)
		{
			//GameFeature에 아주 편한 함수
			//Plugin이 Load될때마다 OnGameFeaturePluginLoadComplete 함수 호출
			UGameFeaturesSubsystem::Get().LoadAndActivateGameFeaturePlugin(PluginURL, FGameFeaturePluginLoadComplete::CreateUObject(this, &ThisClass::OnGameFeaturePluginLoadComplete));
		}
	}
	else
	{
		OnExperienceFullLoadCompleted();
	}
}

void ULExperienceManagerComponent::OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result)
{
	// decrement the number of plugins that are loading
	NumGameFeaturePluginsLoading--;
	//Plugin 활성화 될때마다 cnt 감소

	if (NumGameFeaturePluginsLoading == 0)
	{
		//플러그인이 모두 활성화 된 경우 FullLoadCompleted 함수 호출
		OnExperienceFullLoadCompleted();
	}
}

void ULExperienceManagerComponent::OnExperienceFullLoadCompleted()
{
	check(LoadState != ELExperienceLoadState::Loaded);

	LoadState = ELExperienceLoadState::ExecutingActions;

	// Execute the actions
	FGameFeatureActivatingContext Context;

	// Only apply to our specific world context if set
	const FWorldContext* ExistingWorldContext = GEngine->GetWorldContextFromWorld(GetWorld());
	if (ExistingWorldContext)
	{
		Context.SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle);
	}

	auto ActivateListOfActions = [&Context](const TArray<UGameFeatureAction*>& ActionList)
		{
			for (UGameFeatureAction* Action : ActionList)
			{
				if (Action != nullptr)
				{
					//@TODO: The fact that these don't take a world are potentially problematic in client-server PIE
					// The current behavior matches systems like gameplay tags where loading and registering apply to the entire process,
					// but actually applying the results to actors is restricted to a specific world
					Action->OnGameFeatureRegistering();
					Action->OnGameFeatureLoading();
					Action->OnGameFeatureActivating(Context);
				}
			}
		};

	ActivateListOfActions(CurrentExperience->Actions);
	for (const TObjectPtr<ULExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
		if (ActionSet != nullptr)
		{
			ActivateListOfActions(ActionSet->Actions);
		}
	}

	LoadState = ELExperienceLoadState::Loaded;

	//GameMode, PlayerState에서 이벤트를 받을 수 있도록 Broadcast
	OnExperienceLoaded.Broadcast(CurrentExperience);
	OnExperienceLoaded.Clear();
}
