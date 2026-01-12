// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CommonUserSubsystem.generated.h"

/**
 *
 */
UCLASS(BlueprintType)
class COMMONUSER_API UCommoneSession_HostSessionRequest : public UObject
{
	GENERATED_BODY()
public:
	/** MapID -> Text로 변환 */
	FString GetMapName() const;

	/** ServerTravel에 전달할 최종 URL을 생성한다 */
	FString ConstructTravelURL() const;

	/** 준비할 MapID (맵 경로) */
	UPROPERTY(BlueprintReadWrite, Category = Session)
	FPrimaryAssetId MapID;

	/** 전달할 CmdArgs */
	UPROPERTY(BlueprintReadWrite, Category = Session)
	TMap<FString, FString> ExtraArgs;
};

/**
 * 
 */
UCLASS()
class COMMONUSER_API UCommonUserSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UCommonUserSubsystem() { }

	UFUNCTION(BlueprintCallable, Category = Session)
	void HostSession(APlayerController* HostingPlayer, UCommoneSession_HostSessionRequest* Request);

	/** 맵의 경로로 보면 된다 */
	FString PendingTravelURL;
};
