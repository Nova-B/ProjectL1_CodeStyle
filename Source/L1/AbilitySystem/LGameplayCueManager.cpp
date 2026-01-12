// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/LGameplayCueManager.h"
#include "AbilitySystemGlobals.h"
#include "GameplayCueSet.h"
#include "Engine/AssetManager.h"

ULGameplayCueManager::ULGameplayCueManager(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

ULGameplayCueManager* ULGameplayCueManager::Get()
{
	return Cast<ULGameplayCueManager>(UAbilitySystemGlobals::Get().GetGameplayCueManager());
}

const FPrimaryAssetType UFortAssetManager_GameplayCueRefsType = TEXT("GameplayCueRefs");
const FName UFortAssetManager_GameplayCueRefsName = TEXT("GameplayCueReferences");
const FName UFortAssetManager_LoadStateClient = FName(TEXT("Client"));

void ULGameplayCueManager::RefreshGameplayCuePrimaryAsset()
{
	//ULGameFeature_AddGameplayCuePaths::OnGameFeatureRegistering에서 호출됨.
	//해당 함수에서 CueManager에 CueSet을 등록했다. 이는 게임플레이 태그를 통해 CueSet을 찾기 위해 등록한 것이다.
	//현재 함수에서는 PrimaryAssetManager에 Cue의 SoftObjectPath를 등록한다.
	//이는 UOject인 cue를 scan 가능하도록 하기 위함이다.

	TArray<FSoftObjectPath> CuePaths;
	//참고 GetEditorCueSet도 존재함
	UGameplayCueSet* RuntimeGameplayCueSet = GetRuntimeCueSet();
	if (RuntimeGameplayCueSet)
	{
		RuntimeGameplayCueSet->GetSoftObjectPaths(CuePaths);
	}

	FAssetBundleData BundleData;
	//UFortAssetManager_LoadStateClient -> 서버에서는 Effect인 Cueset이 필요하지 않기 때문에
	//Client에서만 AssetManager에서 Scan 하도록 BundleName을 설정해둔다.

	//아마 ULExperienceManagerComponent::StartExperienceLoad에서 호출할 때 client를 넣어주는 것과 관련있을 것
	BundleData.AddBundleAssetsTruncated(UFortAssetManager_LoadStateClient, CuePaths);

	FPrimaryAssetId PrimaryAssetId = FPrimaryAssetId(UFortAssetManager_GameplayCueRefsType, UFortAssetManager_GameplayCueRefsName);
	UAssetManager::Get().AddDynamicAsset(PrimaryAssetId, FSoftObjectPath(), BundleData);
}
