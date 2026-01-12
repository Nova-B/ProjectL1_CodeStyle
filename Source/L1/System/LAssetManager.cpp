// Fill out your copyright notice in the Description page of Project Settings.


#include "System/LAssetManager.h"
#include "LLogChannels.h"
#include "Character/LPawnData.h"
#include "UI/Inventory/LTUIData.h"
#include "Data/LTitanAssetData.h"
#include "ElectricField/LTElectricFieldPhaseData.h"
#include "ElectricField/LTElectricField.h"
#include "GameplayEffect.h"

ULAssetManager::ULAssetManager()
{
}

ULAssetManager& ULAssetManager::Get()
{
	check(GEngine);

	if (ULAssetManager* Singleton = Cast<ULAssetManager>(GEngine->AssetManager))
	{
		return *Singleton;
	}

	UE_LOG(LCustom, Fatal, TEXT("Invalid AssetManagerClassName in DefaultEngine.ini.  It must be set to LyraAssetManager!"));

	// The following code is not executed due to a fatal error, but the return statement is required.
	return *NewObject<ULAssetManager>();
}

UObject* ULAssetManager::SynchronousLoadAsset(const FSoftObjectPath& AssetPath)
{
	if (AssetPath.IsValid())
	{
		TUniquePtr<FScopeLogTime> LogTimePtr;

		if (ShouldLogAssetLoads())
		{
			// Log how long it takes to load each asset when LogAssetLoads param is set
			LogTimePtr = MakeUnique<FScopeLogTime>(*FString::Printf(TEXT("Synchronously loaded asset [%s]"), *AssetPath.ToString()), nullptr, FScopeLogTime::ScopeLog_Seconds);
		}

		if (UAssetManager::IsInitialized())
		{
			// Use StreamableManager for sync/async loading
			return UAssetManager::GetStreamableManager().LoadSynchronous(AssetPath, false);
		}

		// Fallback to TryLoad if AssetManager is not ready (very slow, avoid in production)
		return AssetPath.TryLoad();
	}

	return nullptr;
}

bool ULAssetManager::ShouldLogAssetLoads()
{
	// Check if logging is enabled via command line parameter
	static bool bLogAssetLoads = FParse::Param(FCommandLine::Get(), TEXT("LogAssetLoads"));
	return bLogAssetLoads;
}

void ULAssetManager::AddLoadedAsset(const UObject* Asset)
{
	// Thread-safe addition since engine may call from multiple threads
	if (ensureAlways(Asset))
	{
		FScopeLock LoadedAssetsLock(&LoadedAssetsCritical);
		LoadedAssets.Add(Asset);
	}
}

void ULAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
}

const ULTUIData* ULAssetManager::GetUIData() const
{
	if (!UIData)
	{
		if (UIDataPath)
		{
			UIData = Cast<ULTUIData>(SynchronousLoadAsset(UIDataPath.ToSoftObjectPath()));
		}
		else
		{
			// Default path if not configured
			FSoftObjectPath DefaultPath(TEXT("/Titan/Data/DA_UIData.DA_UIData"));
			UIData = Cast<ULTUIData>(SynchronousLoadAsset(DefaultPath));
		}
	}
	return UIData;
}

const ULTitanAssetData& ULAssetManager::GetTitanAssetData() const
{
	if (!TitanAssetData)
	{
		if (TitanAssetDataPath.IsValid())
		{
			TitanAssetData = Cast<ULTitanAssetData>(SynchronousLoadAsset(TitanAssetDataPath.ToSoftObjectPath()));
		}
	}
	check(TitanAssetData);
	return *TitanAssetData;
}

const ULTElectricFieldPhaseData* ULAssetManager::GetElectricFieldPhaseData() const
{
	if (!ElectricFieldPhaseData)
	{
		if (ElectricFieldPhaseDataPath.IsValid())
		{
			ElectricFieldPhaseData = Cast<ULTElectricFieldPhaseData>(SynchronousLoadAsset(ElectricFieldPhaseDataPath.ToSoftObjectPath()));
		}
	}
	return ElectricFieldPhaseData;
}

TSubclassOf<ALTElectricField> ULAssetManager::GetElectricFieldClass() const
{
	return GetTitanAssetData().GetClassByName<ALTElectricField>(TEXT("ElectricFieldClass"));
}

TSubclassOf<UGameplayEffect> ULAssetManager::GetElectricFieldDamageClass() const
{
	return GetTitanAssetData().GetClassByName<UGameplayEffect>(TEXT("ElectricFieldDamageClass"));
}
