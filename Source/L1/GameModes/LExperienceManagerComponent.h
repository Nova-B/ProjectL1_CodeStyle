// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/GameStateComponent.h"
#include "GameFeaturePluginOperationResult.h"
#include "LExperienceManagerComponent.generated.h"

class ULExperienceDefinition;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnLExperienceLoaded, const ULExperienceDefinition* /*Experience*/);

enum class ELExperienceLoadState
{
	Unloaded,
	Loading,
	LoadingGameFeatures,
	ExecutingActions,
	Loaded,
	Deactivating
};
/**
 * Experience를 로드하고 관리하는 컴포넌트`
 */
UCLASS()
class L1_API ULExperienceManagerComponent : public UGameStateComponent
{
	GENERATED_BODY()
	
public:
	ULExperienceManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// Tries to set the current experience, either a UI or gameplay one
	void SetCurrentExperience(FPrimaryAssetId ExperienceId);

	// Ensures the delegate is called once the experience has been loaded
	// If the experience has already loaded, calls the delegate immediately
	void CallOrRegister_OnExperienceLoaded(FOnLExperienceLoaded::FDelegate&& Delegate);

	// This returns the current experience if it is fully loaded, asserting otherwise
	// (i.e., if you called it too soon)
	const ULExperienceDefinition* GetCurrentExperienceChecked() const;

	// Returns true if the experience is fully loaded
	FORCEINLINE bool IsExperienceLoaded() const;

private:
	void StartExperienceLoad();
	void OnExperienceLoadComplete();
	void OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result);
	void OnExperienceFullLoadCompleted();

private:
	/** 로딩할 Experience Definition */
	UPROPERTY()
	TObjectPtr<const ULExperienceDefinition> CurrentExperience;

	ELExperienceLoadState LoadState = ELExperienceLoadState::Unloaded;

	/** Delegate called when the experience has finished loading */
	FOnLExperienceLoaded OnExperienceLoaded;

private:
	int32 NumGameFeaturePluginsLoading = 0;
	TArray<FString> GameFeaturePluginURLs;
};
