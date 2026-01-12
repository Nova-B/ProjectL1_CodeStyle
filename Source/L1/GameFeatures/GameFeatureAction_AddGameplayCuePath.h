// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFeatureAction.h"
#include "UObject/SoftObjectPath.h"
#include "GameFeatureAction_AddGameplayCuePath.generated.h"

//World Action Base를 상속받지 않네?
//Effect 관련 경로 추가해주는 액션
//world나 gamemode가 바뀐다고 해서 굳이 Effect가 바뀌거나 안 쓰이는 것이 아님.
//즉 world와 관계없이 Client인 경우 미리 등록해두는 방식을 사용
//GameFeatureSubsystem이 EngineSubsystem이므로 가능한 방식이기도 함
//실제 EngineSubsystem의 Register 단계에서 구독자 패턴(옵저버 패턴)을 활용해 등록이 진행됨

/**
 * GameFeatureAction responsible for adding gameplay cue paths to the gameplay cue manager.
 *
 * @see UAbilitySystemGlobals::GameplayCueNotifyPaths
 */
UCLASS(MinimalAPI, meta = (DisplayName = "Add Gameplay Cue Path"))
class UGameFeatureAction_AddGameplayCuePath final : public UGameFeatureAction
{
	GENERATED_BODY()

public:
	UGameFeatureAction_AddGameplayCuePath();

	const TArray<FDirectoryPath>& GetDirectoryPathsToAdd() const { return DirectoryPathsToAdd; }

private:
	/** List of paths to register to the gameplay cue manager. These are relative tot he game content directory */
	UPROPERTY(EditAnywhere, Category = "Game Feature | Gameplay Cues", meta = (RelativeToGameContentDir, LongPackageName))
	TArray<FDirectoryPath> DirectoryPathsToAdd;
};