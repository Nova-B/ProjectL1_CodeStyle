// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Character/LCharacter.h"
#include "LTitanCharacter.generated.h"

class ULHookComponent;
class ULTitanMovementComponent;
class UCableComponent;
class ULTInventoryManagerComponent;
class ULTItemTemplate;
class ULTItemInstance;
enum class ELTItemRarity : uint8;

/**
 * ALTitanCharacter - Titan Hook System Character
 * Extends ALCharacter with hook mechanics for grappling gameplay
 */
UCLASS()
class TITANRUNTIME_API ALTitanCharacter : public ALCharacter
{
	GENERATED_BODY()

public:
	ALTitanCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~ Getters
	UFUNCTION(BlueprintPure, Category = "Titan|Character")
	ULHookComponent* GetHookComponent() const { return HookComponent; }

	UFUNCTION(BlueprintPure, Category = "Titan|Character")
	ULTitanMovementComponent* GetTitanMovementComponent() const;

	UFUNCTION(BlueprintPure, Category = "Titan|Character")
	UCableComponent* GetRightCableComponent() const { return RightCableComponent; }

	UFUNCTION(BlueprintPure, Category = "Titan|Character")
	UCableComponent* GetLeftCableComponent() const { return LeftCableComponent; }

	UFUNCTION(BlueprintPure, Category = "Titan|Character")
	ULTInventoryManagerComponent* GetInventoryManager() const;

	//~ Hook Interface
	UFUNCTION(BlueprintCallable, Category = "Titan|Hook")
	void FireHook(bool bIsRightHook);

	UFUNCTION(BlueprintCallable, Category = "Titan|Hook")
	void ReleaseHook(bool bIsRightHook);

	//~ Inventory Interface
	/** 인벤토리 디버그 출력 (콘솔 명령어) */
	UFUNCTION(Exec)
	void PrintInventory();

	/** 인벤토리 그리드 디버그 출력 (콘솔 명령어) */
	UFUNCTION(Exec)
	void PrintGrid();

	/** 인벤토리에 아이템 추가 */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	ULTItemInstance* AddItemToInventory(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count = 1);

protected:
	virtual void BeginPlay() override;

private:
	/** Hook management component - handles dual hook mechanics */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Titan|Hook", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ULHookComponent> HookComponent;

	/** Right cable component for rope visualization */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Titan|Hook", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCableComponent> RightCableComponent;

	/** Left cable component for rope visualization */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Titan|Hook", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCableComponent> LeftCableComponent;
};
