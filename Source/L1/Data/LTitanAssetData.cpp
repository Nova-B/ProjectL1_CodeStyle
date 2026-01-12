// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTitanAssetData.h"

#include "System/LAssetManager.h"
#include "UObject/ObjectSaveContext.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTitanAssetData)

const ULTitanAssetData& ULTitanAssetData::Get()
{
	return ULAssetManager::Get().GetTitanAssetData();
}

#if WITH_EDITOR
void ULTitanAssetData::PreSave(FObjectPreSaveContext ObjectSaveContext)
{
	Super::PreSave(ObjectSaveContext);

	AssetNameToPath.Empty();
	AssetLabelToSet.Empty();

	// 그룹 이름으로 정렬
	AssetGroupNameToSet.KeySort([](const FName& A, const FName& B)
	{
		return (A.Compare(B) < 0);
	});

	// 에셋 이름 -> 경로 맵 및 라벨 -> 에셋 세트 맵 생성
	for (const auto& Pair : AssetGroupNameToSet)
	{
		const FLTAssetSet& AssetSet = Pair.Value;
		for (FLTAssetEntry AssetEntry : AssetSet.AssetEntries)
		{
			AssetNameToPath.Emplace(AssetEntry.AssetName, AssetEntry.AssetPath);
			for (const FName& Label : AssetEntry.AssetLabels)
			{
				AssetLabelToSet.FindOrAdd(Label).AssetEntries.Emplace(AssetEntry);
			}
		}
	}
}

EDataValidationResult ULTitanAssetData::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	for (const auto& Pair : AssetGroupNameToSet)
	{
		const FLTAssetSet& AssetSet = Pair.Value;
		for (int32 i = 0; i < AssetSet.AssetEntries.Num(); i++)
		{
			const FLTAssetEntry& AssetEntry = AssetSet.AssetEntries[i];
			if (AssetEntry.AssetName.IsNone())
			{
				Context.AddError(FText::FromString(FString::Printf(TEXT("Asset Name is None : [Group Name : %s] - [Entry Index : %d]"), *Pair.Key.ToString(), i)));
				Result = EDataValidationResult::Invalid;
			}

			if (AssetEntry.AssetPath.IsValid() == false)
			{
				Context.AddError(FText::FromString(FString::Printf(TEXT("Asset Path is Invalid : [Group Name : %s] - [Entry Index : %d]"), *Pair.Key.ToString(), i)));
				Result = EDataValidationResult::Invalid;
			}
		}
	}

	return Result;
}
#endif // WITH_EDITOR

FSoftObjectPath ULTitanAssetData::GetAssetPathByName(const FName& AssetName) const
{
	const FSoftObjectPath* AssetPath = AssetNameToPath.Find(AssetName);
	ensureAlwaysMsgf(AssetPath, TEXT("Can't find Asset Path from Asset Name [%s]."), *AssetName.ToString());
	return AssetPath ? *AssetPath : FSoftObjectPath();
}

const FLTAssetSet& ULTitanAssetData::GetAssetSetByLabel(const FName& Label) const
{
	const FLTAssetSet* AssetSet = AssetLabelToSet.Find(Label);
	ensureAlwaysMsgf(AssetSet, TEXT("Can't find Asset Set from Label [%s]."), *Label.ToString());
	static FLTAssetSet EmptySet;
	return AssetSet ? *AssetSet : EmptySet;
}
