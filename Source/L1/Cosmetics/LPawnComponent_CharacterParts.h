// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/PawnComponent.h"
#include "LCosmeticAnimationTypes.h"
#include "LCharacterPartTypes.h"

#include "LPawnComponent_CharacterParts.generated.h"

struct FLAnimBodyStyleSelectionSet;

class AActor;
class UChildActorComponent;
class UObject;
class USceneComponent;
class USkeletalMeshComponent;

//TODO 학습내용
// Entry와 List로 나누는 이유
// Dedicate Server에서는 배열 요소 1000개중 하나만 바뀌어도 1000개를 다 보내야 한다
// 이를 방지하기 위해 Networl Serialize Array라는 고급 문법을 사용
// 이 문법을 사용하면 배열의 요소가 바뀌었을 때 바뀐 요소만 보내게 된다
// 이를 위해 배열 역할의 List를 만들고, 배열 요소 역할을 하는 Entry를 분리하는 방식으로 구현

USTRUCT()
struct FLAppliedCharacterPartEntry
{
	GENERATED_BODY()

	FLAppliedCharacterPartEntry()
	{}
private:
	friend FLCharacterPartList;

private:
	// The character part being represented
	// Character Part 메타 데이터
	UPROPERTY()
	FLCharacterPart Part;

	// Handle index we returned to the user (server only)
	/** Characterpart List에서 할당받은 핸들값(LControllerCharacterPartEntry의 handle값과 같아야 함 -> 같은 handle이면 같은 part */
	UPROPERTY()
	int32 PartHandle = INDEX_NONE;

	// The spawned actor instance (client only)
	/** 생성된 인스턴스 Character part용 액터 컴포넌트 */
	UPROPERTY()
	TObjectPtr<UChildActorComponent> SpawnedComponent = nullptr;
};

/** 실질적으로 CharacterPart를 관리하는 클래스 */
USTRUCT(BlueprintType)
struct FLCharacterPartList
{
	GENERATED_BODY()

	FLCharacterPartList()
		: OwnerComponent(nullptr)
	{
	}

	FLCharacterPartList(ULPawnComponent_CharacterParts* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}

public:
	FLCharacterPartHandle AddEntry(FLCharacterPart NewPart);
	void RemoveEntry(FLCharacterPartHandle Handle);

	FGameplayTagContainer CollectCombinedTags() const;

private:
	bool SpawnActorForEntry(FLAppliedCharacterPartEntry& Entry);
	bool DestroyActorForEntry(FLAppliedCharacterPartEntry& Entry);

private:
	// Replicated list of equipment entries
	/** 현재 인스턴스화 된 Character Part */
	UPROPERTY()
	TArray<FLAppliedCharacterPartEntry> Entries;

	// The component that contains this list
	/** 해당 FLCharacterPartList를 가진 owner */
	UPROPERTY()
	TObjectPtr<ULPawnComponent_CharacterParts> OwnerComponent;

	/** PartHandle의 값을 할당 및 관리함 */
	int32 PartHandleCounter = 0;
};

/**
 * 
 */
UCLASS()
class L1_API ULPawnComponent_CharacterParts : public UPawnComponent
{
	GENERATED_BODY()
	
public:
	ULPawnComponent_CharacterParts(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// Adds a character part to the actor that owns this customization component, should be called on the authority only
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = Cosmetics)
	FLCharacterPartHandle AddCharacterPart(const FLCharacterPart& NewPart);

	// Removes a previously added character part from the actor that owns this customization component, should be called on the authority only
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = Cosmetics)
	void RemoveCharacterPart(FLCharacterPartHandle Handle);

	// If the parent actor is derived from ACharacter, returns the Mesh component, otherwise nullptr
	USkeletalMeshComponent* GetParentMeshComponent() const;

	// Returns the scene component to attach the spawned actors to
	// If the parent actor is derived from ACharacter, we'll use the Mesh component, otherwise the root component
	USceneComponent* GetSceneComponentToAttachTo() const;

	// Returns the set of combined gameplay tags from attached character parts, optionally filtered to only tags that start with the specified root
	UFUNCTION(BlueprintCallable, BlueprintPure = false, BlueprintCosmetic, Category = Cosmetics)
	FGameplayTagContainer GetCombinedTags(FGameplayTag RequiredPrefix) const;

	void BroadcastChanged();

private:
	// List of character parts
	UPROPERTY(Transient)
	FLCharacterPartList CharacterPartList;

	// Rules for how to pick a body style mesh for animation to play on, based on character part cosmetics tags
	UPROPERTY(EditAnywhere, Category = Cosmetics)
	FLAnimBodyStyleSelectionSet BodyMeshes;
};
