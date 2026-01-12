// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LUserFacingExperienceDefinition.generated.h"

class UCommoneSession_HostSessionRequest;

/**
 * Gamemode 대체 시스템. 작은 Gamemode라 생각하면 된다.
 * UE4->5로 넘어오며 Forward Compotable을 지원하며 Gamemode가 무거워짐에 따른 대처법
 */

UCLASS()
class L1_API ULUserFacingExperienceDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	//Pure를 false 하면 Blueprint Excute바가 생긴다
	UFUNCTION(BlueprintCallable, BlueprintPure = false)
	UCommoneSession_HostSessionRequest* CreateHostSessionRequest() const;

	/** The specific map to load */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Experience, meta = (AllowedTypes = "Map"))
	FPrimaryAssetId MapID;

	/** The gameplay experience to load */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Experience, meta = (AllowedTypes = "LExperienceDefinition"))
	FPrimaryAssetId ExperienceID;
};
