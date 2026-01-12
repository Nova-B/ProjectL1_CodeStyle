// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Item/LTItemInstance.h"
#include "LTUIData.generated.h"

class ULTInventorySlotWidget;
class ULTInventoryEntryWidget;
class ULTEquipmentSlotWidget;

/**
 * FLTItemRarityInfo
 * Rarity UI Info
 */
USTRUCT(BlueprintType)
struct FLTItemRarityInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, meta = (HideAlphaChannel))
	FColor Color = FColor::White;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UTexture2D> EntryTexture;
};

/**
 * ULTUIData
 * Inventory UI Data Asset
 */
UCLASS(BlueprintType, Const, meta = (DisplayName = "LT UI Data"))
class L1_API ULTUIData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Singleton Get (Load from AssetManager) */
	static const ULTUIData& Get();

public:
	/** Get rarity color */
	UFUNCTION(BlueprintCallable, Category = "UI")
	FColor GetRarityColor(ELTItemRarity ItemRarity) const;

	/** Get rarity texture */
	UFUNCTION(BlueprintCallable, Category = "UI")
	UTexture2D* GetRarityTexture(ELTItemRarity ItemRarity) const;

public:
	/** Unit slot pixel size */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FIntPoint UnitSlotSize = FIntPoint(64, 64);

	/** Inventory slot widget class */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<ULTInventorySlotWidget> InventorySlotWidgetClass;

	/** Inventory entry widget class */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<ULTInventoryEntryWidget> InventoryEntryWidgetClass;

	/** Equipment slot widget class */
	UPROPERTY(EditDefaultsOnly, Category = "Equipment")
	TSubclassOf<ULTEquipmentSlotWidget> EquipmentSlotWidgetClass;

private:
	/** Rarity UI infos */
	UPROPERTY(EditDefaultsOnly, Category = "Rarity", meta = (ArraySizeEnum = "/Script/L1.ELTItemRarity"))
	FLTItemRarityInfo RarityInfos[static_cast<int32>(ELTItemRarity::Legendary) + 1];
};
