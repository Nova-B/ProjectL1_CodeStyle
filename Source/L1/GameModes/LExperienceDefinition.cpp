// Fill out your copyright notice in the Description page of Project Settings.


#include "LExperienceDefinition.h"
#include "Character/LPawnData.h"
#include "GameFeatureAction.h"

ULExperienceDefinition::ULExperienceDefinition(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

#if WITH_EDITORONLY_DATA
void ULExperienceDefinition::UpdateAssetBundleData()
{
	//내부 로직을 보면 UObject, UPROPERTY, USTRUCT 등등을 리플렉션을 활용해 돌아보고 있다.
	//해당 로직을 통해 meta = (AssetBundles = "Client"), meta = (AssetBundles = "Server")
	//등의 메타데이터가 설정된 UPROPERTY를 AssetManager의 Bundle에 넣을 수 있다.
	//ex) GameFeature_AddWidget에서 Layout은 서버에서는 로드될 필요가 없으므로 클라이언트에서만 로드시킨다.
	Super::UpdateAssetBundleData();

	for (UGameFeatureAction* Action : Actions)
	{
		if (Action)
		{
			Action->AddAdditionalAssetBundleData(AssetBundleData);
		}
	}
}
#endif
