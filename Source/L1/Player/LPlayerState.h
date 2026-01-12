// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "LPlayerState.generated.h"

class ULExperienceDefinition;
class ULPawnData;
class ULAbilitySystemComponent;
class ALPlayerController;

/**
 * 
 */
UCLASS()
class L1_API ALPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	ALPlayerState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category = "L|PlayerState")
	ALPlayerController* GetLPlayerController() const;

	UFUNCTION(BlueprintCallable, Category = "L|PlayerState")
	ULAbilitySystemComponent* GetLAbilitySystemComponent() const { return AbilitySystemComponent; }


	virtual void PostInitializeComponents() override;
	
	template <class T>
	const T* GetPawnData() const { return Cast<T>(PawnData); }

	void SetPawnData(const ULPawnData* InPawnData);
private:
	void OnExperienceLoaded(const ULExperienceDefinition* CurrentExperience);

protected:
	UPROPERTY()
	TObjectPtr<const ULPawnData> PawnData;

private:
	// The ability system component sub-object used by player characters.
	UPROPERTY(VisibleAnywhere, Category = "L|PlayerState")
	TObjectPtr<ULAbilitySystemComponent> AbilitySystemComponent;

	// Health attribute set used by this actor.
	UPROPERTY()
	TObjectPtr<const class ULHealthSet> HealthSet;
	// Combat attribute set used by this actor.
	UPROPERTY()
	TObjectPtr<const class ULCombatSet> CombatSet;
};
