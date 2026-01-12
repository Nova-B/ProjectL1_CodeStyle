// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFeatureStateChangeObserver.h"
#include "GameFeaturesProjectPolicies.h"

#include "LGameFeaturePolicy.generated.h"

class FName;
class UGameFeatureData;
struct FPrimaryAssetId;

/**
 * Manager to keep track of the state machines that bring a game feature plugin into memory and active
 * This class discovers plugins either that are built-in and distributed with the game or are reported externally (i.e. by a web service or other endpoint)
 */
//GameFeatureSubsystem에서 원하는 규칙을 만들고 싶을때
//UDefaultGameFeaturesProjectPolicies를 상속받아 사용하면 됨
//해당 클래스는 ULGameFeature_AddGameplayCuePaths를 GameFeatureSubsystem에 구독자 패턴으로 등록하고 해제하는 역할을 한다
UCLASS(MinimalAPI)
class ULGameFeaturePolicy : public UDefaultGameFeaturesProjectPolicies
{
	GENERATED_BODY()

public:
	ULGameFeaturePolicy(const FObjectInitializer& ObjectInitializer);

	//~UGameFeaturesProjectPolicies interface
	virtual void InitGameFeatureManager() override;
	virtual void ShutdownGameFeatureManager() override;
	//~End of UGameFeaturesProjectPolicies interface
private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UObject>> Observers;
};

// IGameFeatureStateChangeObserver -> 이름부터 옵저버 패턴
// GameFeatureSystem의 여러 단계를 옵저버 패턴으로 알 수 있음.
// GameFeature Plugin이 Registering, Unregistering 단계에서 Gameplaycue Paths를 등록 -> Gameplaycue를 스캔할 수 있도록 한다

UCLASS()
class ULGameFeature_AddGameplayCuePaths : public UObject, public IGameFeatureStateChangeObserver
{
	GENERATED_BODY()

public:
	virtual void OnGameFeatureRegistering(const UGameFeatureData* GameFeatureData, const FString& PluginName, const FString& PluginURL) override;
	virtual void OnGameFeatureUnregistering(const UGameFeatureData* GameFeatureData, const FString& PluginName, const FString& PluginURL) override;
};