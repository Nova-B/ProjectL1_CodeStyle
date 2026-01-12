// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "LCharacterPartTypes.generated.h"


struct FLCharacterPartList;

// A handle created by adding a character part entry, can be used to remove it later
USTRUCT(BlueprintType)
struct FLCharacterPartHandle
{
	GENERATED_BODY()

	void Reset()
	{
		PartHandle = INDEX_NONE;
	}

	bool IsValid() const
	{
		return PartHandle != INDEX_NONE;
	}

private:
	UPROPERTY()
	int32 PartHandle = INDEX_NONE;

	friend FLCharacterPartList;
};

//////////////////////////////////////////////////////////////////////
// A character part request

USTRUCT(BlueprintType)
struct FLCharacterPart
{
	GENERATED_BODY()

	// The part to spawn
	/** Part로 생성된 Actor의 class 정보를 가지고 있다(Actor를 생성하여 붙인다) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> PartClass;

	// The socket to attach the part to (if any)
	/** Part를 액터로 소환하여 붙인다. 특정 Bone에 붙여야 할 때 사용(기본적으로는 Root에 attach) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName;

};