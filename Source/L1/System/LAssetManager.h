// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "LAssetManager.generated.h"

class ULPawnData;
class ULTUIData;
class ULTitanAssetData;
class ULTElectricFieldPhaseData;
class ALTElectricField;
class UGameplayEffect;

/**
 *
 */
UCLASS(config=Game)
class L1_API ULAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:
	ULAssetManager();

	/** Returns the AssetManager singleton object */
	static ULAssetManager& Get();

	/** Returns the asset referenced by a TSoftObjectPtr.This will synchronously load the asset if it's not already loaded. */
	template<typename AssetType>
	static AssetType* GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);

	/** Returns the subclass referenced by a TSoftClassPtr.This will synchronously load the asset if it's not already loaded. */
	template<typename AssetType>
	static TSubclassOf<AssetType> GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory = true);

	/** Returns the UI Data asset */
	const ULTUIData* GetUIData() const;

	/** Returns the Titan Asset Data */
	const ULTitanAssetData& GetTitanAssetData() const;

	/** Returns the ElectricField Phase Data */
	const ULTElectricFieldPhaseData* GetElectricFieldPhaseData() const;

	/** Returns the ElectricField Actor class */
	TSubclassOf<ALTElectricField> GetElectricFieldClass() const;

	/** Returns the ElectricField Damage GameplayEffect class */
	TSubclassOf<UGameplayEffect> GetElectricFieldDamageClass() const;

protected:
	/** Synchronously load asset with optional time logging */
	static UObject* SynchronousLoadAsset(const FSoftObjectPath& AssetPath);
	static bool ShouldLogAssetLoads();

	// Thread safe way of adding a loaded asset to keep in memory.
	void AddLoadedAsset(const UObject* Asset);

	//~UAssetManager interface
	virtual void StartInitialLoading() override;

private:

	/** Assets loaded and tracked by the asset manager to prevent GC */
	UPROPERTY()
	TSet<TObjectPtr<const UObject>> LoadedAssets;

	// Used for a scope lock when modifying the list of load assets.
	FCriticalSection LoadedAssetsCritical;

	/** UI Data Asset */
	UPROPERTY()
	mutable TObjectPtr<ULTUIData> UIData;

	/** UI Data Asset Path */
	UPROPERTY(Config)
	TSoftObjectPtr<ULTUIData> UIDataPath;

	/** Titan Asset Data */
	UPROPERTY()
	mutable TObjectPtr<ULTitanAssetData> TitanAssetData;

	/** Titan Asset Data Path */
	UPROPERTY(Config)
	TSoftObjectPtr<ULTitanAssetData> TitanAssetDataPath;

	/** ElectricField Phase Data */
	UPROPERTY()
	mutable TObjectPtr<ULTElectricFieldPhaseData> ElectricFieldPhaseData;

	/** ElectricField Phase Data Path */
	UPROPERTY(Config)
	TSoftObjectPtr<ULTElectricFieldPhaseData> ElectricFieldPhaseDataPath;
};

template<typename AssetType>
AssetType* ULAssetManager::GetAsset(const TSoftObjectPtr<AssetType>& AssetPointer, bool bKeepInMemory)
{
	AssetType* LoadedAsset = nullptr;

	const FSoftObjectPath& AssetPath = AssetPointer.ToSoftObjectPath();

	if (AssetPath.IsValid())
	{
		LoadedAsset = AssetPointer.Get();
		if (!LoadedAsset)
		{
			LoadedAsset = Cast<AssetType>(SynchronousLoadAsset(AssetPath));
			ensureAlwaysMsgf(LoadedAsset, TEXT("Failed to load asset [%s]"), *AssetPointer.ToString());
		}

		if (LoadedAsset && bKeepInMemory)
		{
			// Add to loaded assets for thread-safe memory management
			Get().AddLoadedAsset(Cast<UObject>(LoadedAsset));
		}
	}

	return LoadedAsset;
}

template<typename AssetType>
TSubclassOf<AssetType> ULAssetManager::GetSubclass(const TSoftClassPtr<AssetType>& AssetPointer, bool bKeepInMemory)
{
	TSubclassOf<AssetType> LoadedSubclass;

	const FSoftObjectPath& AssetPath = AssetPointer.ToSoftObjectPath();

	if (AssetPath.IsValid())
	{
		LoadedSubclass = AssetPointer.Get();
		if (!LoadedSubclass)
		{
			LoadedSubclass = Cast<UClass>(SynchronousLoadAsset(AssetPath));
			ensureAlwaysMsgf(LoadedSubclass, TEXT("Failed to load asset class [%s]"), *AssetPointer.ToString());
		}

		if (LoadedSubclass && bKeepInMemory)
		{
			// Add to loaded assets for thread-safe memory management
			Get().AddLoadedAsset(Cast<UObject>(LoadedSubclass));
		}
	}

	return LoadedSubclass;
}