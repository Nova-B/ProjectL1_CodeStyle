// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LGameModeBase.generated.h"

class ULExperienceDefinition;
class ULPawnData;
/**
 * 
 */
UCLASS()
class L1_API ALGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ALGameModeBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category = "L1|Pawn")
	const ULPawnData* GetPawnDataForController(const AController* InController) const;

	//~AGameModeBase interface
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void InitGameState() override;

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	//Implementation -> UPROPERTY(BlueprintnativeEvent)
	//BP와 C++모두에서 구현 가능. C++ 구현 시 C++을 우선시함
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;
	//~End of AGameModeBase interface

protected:
	void OnMatchAssignmentGiven(FPrimaryAssetId ExperienceId, const FString& ExperienceIdSource);

	void HandleMatchAssignmentIfNotExpectingOne();


protected:
	void OnExperienceLoaded(const ULExperienceDefinition* CurrentExperience);

	bool IsExperienceLoaded() const;
};
