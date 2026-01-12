// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LTItemInstance.h"
#include "LTPickupableItem.generated.h"

class ULTItemTemplate;
class USceneComponent;
class USphereComponent;
class UStaticMeshComponent;

/**
 * ALTPickupableItem
 * 월드에 배치되어 플레이어가 주울 수 있는 아이템 Actor
 */
UCLASS(Blueprintable)
class L1_API ALTPickupableItem : public AActor
{
	GENERATED_BODY()

public:
	ALTPickupableItem();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

public:
	//~ Getters
	UFUNCTION(BlueprintCallable, Category = "Item")
	TSubclassOf<ULTItemTemplate> GetItemTemplateClass() const { return ItemTemplateClass; }

	UFUNCTION(BlueprintCallable, Category = "Item")
	ELTItemRarity GetItemRarity() const { return ItemRarity; }

	UFUNCTION(BlueprintCallable, Category = "Item")
	int32 GetStackCount() const { return StackCount; }

	/** 픽업 후 개수 감소 (일부만 주운 경우) */
	void ReduceStackCount(int32 Amount);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> SphereCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	/** 아이템 정의 클래스 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSubclassOf<ULTItemTemplate> ItemTemplateClass;

	/** 아이템 레어도 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	ELTItemRarity ItemRarity = ELTItemRarity::Common;

	/** 스택 개수 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (ClampMin = 1))
	int32 StackCount = 1;
};
