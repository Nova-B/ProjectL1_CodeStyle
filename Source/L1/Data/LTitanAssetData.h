// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LTitanAssetData.generated.h"

/**
 * 에셋 엔트리 구조체
 */
USTRUCT()
struct FLTAssetEntry
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	FName AssetName;

	UPROPERTY(EditDefaultsOnly)
	FSoftObjectPath AssetPath;

	UPROPERTY(EditDefaultsOnly)
	TArray<FName> AssetLabels;
};

/**
 * 에셋 세트 구조체
 */
USTRUCT()
struct FLTAssetSet
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TArray<FLTAssetEntry> AssetEntries;
};

/**
 * Titan 에셋 데이터
 * 게임에서 사용하는 클래스/에셋 경로를 관리합니다.
 */
UCLASS(Const, CollapseCategories, meta = (DisplayName = "Titan Asset Data"))
class L1_API ULTitanAssetData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// 싱글톤 접근
	static const ULTitanAssetData& Get();

protected:
#if WITH_EDITOR
	virtual void PreSave(FObjectPreSaveContext ObjectSaveContext) override;
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif

public:
	// 에셋 이름으로 경로 반환
	FSoftObjectPath GetAssetPathByName(const FName& AssetName) const;

	// 라벨로 에셋 세트 반환
	const FLTAssetSet& GetAssetSetByLabel(const FName& Label) const;

	// 에셋 이름으로 클래스 로드
	template<typename T>
	TSubclassOf<T> GetClassByName(const FName& AssetName) const;

	// 에셋 이름으로 오브젝트 로드
	template<typename T>
	T* GetAssetByName(const FName& AssetName) const;

private:
	// 그룹 이름 -> 에셋 세트 매핑 (에디터에서 편집)
	UPROPERTY(EditDefaultsOnly, Category = "Assets")
	TMap<FName, FLTAssetSet> AssetGroupNameToSet;

	// 에셋 이름 -> 경로 매핑 (PreSave에서 자동 생성)
	UPROPERTY()
	TMap<FName, FSoftObjectPath> AssetNameToPath;

	// 라벨 -> 에셋 세트 매핑 (PreSave에서 자동 생성)
	UPROPERTY()
	TMap<FName, FLTAssetSet> AssetLabelToSet;
};

template<typename T>
TSubclassOf<T> ULTitanAssetData::GetClassByName(const FName& AssetName) const
{
	FSoftObjectPath AssetPath = GetAssetPathByName(AssetName);
	if (AssetPath.IsValid())
	{
		return TSoftClassPtr<T>(AssetPath).LoadSynchronous();
	}
	return nullptr;
}

template<typename T>
T* ULTitanAssetData::GetAssetByName(const FName& AssetName) const
{
	FSoftObjectPath AssetPath = GetAssetPathByName(AssetName);
	if (AssetPath.IsValid())
	{
		return Cast<T>(AssetPath.TryLoad());
	}
	return nullptr;
}
