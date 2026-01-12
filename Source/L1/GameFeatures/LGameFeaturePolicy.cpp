#include "LGameFeaturePolicy.h"

#include "AbilitySystem/LGameplayCueManager.h"
#include "GameFeatureData.h"
#include "GameplayCueSet.h"
#include "AbilitySystemGlobals.h"

#include "GameFeatureAction_AddGameplayCuePath.h"

ULGameFeaturePolicy::ULGameFeaturePolicy(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULGameFeaturePolicy::InitGameFeatureManager()
{
	//GameFeatureSubsystem이 엔진 서브 시스템이라 Init 되는 시점이 엔진 켜지기도 전으로 매우 빠른 단계
	Observers.Add(NewObject<ULGameFeature_AddGameplayCuePaths>());

	UGameFeaturesSubsystem& Subsystem = UGameFeaturesSubsystem::Get();
	for (UObject* Observer : Observers)
	{
		//옵저버 패턴으로 구독
		Subsystem.AddObserver(Observer);
	}

	Super::InitGameFeatureManager();
}

void ULGameFeaturePolicy::ShutdownGameFeatureManager()
{	
	//엔진 종료 시 해제
	Super::ShutdownGameFeatureManager();

	UGameFeaturesSubsystem& Subsystem = UGameFeaturesSubsystem::Get();
	for (UObject* Observer : Observers)
	{
		Subsystem.RemoveObserver(Observer);
	}
	Observers.Empty();
}

void ULGameFeature_AddGameplayCuePaths::OnGameFeatureRegistering(const UGameFeatureData* GameFeatureData, const FString& PluginName, const FString& PluginURL)
{
	TRACE_CPUPROFILER_EVENT_SCOPE(ULyraGameFeature_AddGameplayCuePaths::OnGameFeatureRegistering);

	// GameFeatureData -> ex) ShooterCore
	// PluginName -> 경로

	//경로값 저장
	const FString PluginRootPath = TEXT("/") + PluginName;

	// GameFeature에 등록된 모든 액션 순회
	for (const UGameFeatureAction* Action : GameFeatureData->GetActions())
	{
		// 액션이 UGameFeatureAction_AddGameplayCuePath 타입인지 확인
		if (const UGameFeatureAction_AddGameplayCuePath* AddGameplayCueGFA = Cast<UGameFeatureAction_AddGameplayCuePath>(Action))
		{
			//액션에 등록된 디렉토리 경로를 가져옴
			const TArray<FDirectoryPath>& DirsToAdd = AddGameplayCueGFA->GetDirectoryPathsToAdd();

			if (ULGameplayCueManager* GCM = ULGameplayCueManager::Get())
			{
				// 참고:GCM에는 EditorCueSet과 RuntimeGameplayCueSet이 있음
				// EditorCueSet은 에디터에서만 사용되는 GameplayCueSet
				// RuntimeGameplayCueSet은 런타임에서 사용되는 GameplayCueSet
				UGameplayCueSet* RuntimeGameplayCueSet = GCM->GetRuntimeCueSet();
				const int32 PreInitializeNumCues = RuntimeGameplayCueSet ? RuntimeGameplayCueSet->GameplayCueData.Num() : 0;

				for (const FDirectoryPath& Directory : DirsToAdd)
				{
					FString MutablePath = Directory.Path;
					// OUT MutalbePath -> PluginRootPath에서 가공된 경로 값으로 수정
					UGameFeaturesSubsystem::FixPluginPackagePath(MutablePath, PluginRootPath, false);
					// GCM이 Scan할 수 있는 경로 추가
					GCM->AddGameplayCueNotifyPath(MutablePath, /** bShouldRescanCueAssets = */ false);
				}

				// Rebuild the runtime library with these new paths
				if (!DirsToAdd.IsEmpty())
				{
					// PrimaryAsset 엔진에서 등록하고 바로 설정할 때 경로가 안 뜨는 문제를 해결하기 위해 엔진을 껐다 키는 것과 유사하게 
					// GameplayCueManger가 등록된 경로를 초기화 하도록 함수 호출
					GCM->InitializeRuntimeObjectLibrary();
				}

				const int32 PostInitializeNumCues = RuntimeGameplayCueSet ? RuntimeGameplayCueSet->GameplayCueData.Num() : 0;
				//이전 등록된 CueSet과 현재 등록된 CueSet의 개수가 다르면
				if (PreInitializeNumCues != PostInitializeNumCues)
				{
					//RefreshGameplayCuePrimaryAsset는 Custom Method이다.
					//이전에 등록된 CueSet과 현재 등록된 CueSet의 개수가 다르면
					// RefreshGameplayCuePrimaryAsset를 호출하여 PrimaryAsset에서도 UOject인 cue를 Scan할 수 있도록 등록
					GCM->RefreshGameplayCuePrimaryAsset();
				}
			}
		}
	}
}

void ULGameFeature_AddGameplayCuePaths::OnGameFeatureUnregistering(const UGameFeatureData* GameFeatureData, const FString& PluginName, const FString& PluginURL)
{
	//RemoveGameplayCueNotifyPath 빼고는 Register 로직과 동일함
	const FString PluginRootPath = TEXT("/") + PluginName;
	for (const UGameFeatureAction* Action : GameFeatureData->GetActions())
	{
		if (const UGameFeatureAction_AddGameplayCuePath* AddGameplayCueGFA = Cast<UGameFeatureAction_AddGameplayCuePath>(Action))
		{
			const TArray<FDirectoryPath>& DirsToAdd = AddGameplayCueGFA->GetDirectoryPathsToAdd();

			if (UGameplayCueManager* GCM = UAbilitySystemGlobals::Get().GetGameplayCueManager())
			{
				int32 NumRemoved = 0;
				for (const FDirectoryPath& Directory : DirsToAdd)
				{
					FString MutablePath = Directory.Path;
					UGameFeaturesSubsystem::FixPluginPackagePath(MutablePath, PluginRootPath, false);
					NumRemoved += GCM->RemoveGameplayCueNotifyPath(MutablePath, /** bShouldRescanCueAssets = */ false);
				}

				ensure(NumRemoved == DirsToAdd.Num());

				// Rebuild the runtime library only if there is a need to
				if (NumRemoved > 0)
				{
					GCM->InitializeRuntimeObjectLibrary();
				}
			}
		}
	}
}
