// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "AbilitySystemInterface.h"
#include "LCharacter.generated.h"

class ULPawnExtensionComponent;
class ULHealthComponent;
class ULCameraComponent;

UCLASS()
class L1_API ALCharacter : public AModularCharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	* Implement IAbilitySystemInterface
	*/
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:

	virtual void OnAbilitySystemInitialized();
	virtual void OnAbilitySystemUninitialized();

private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "L|Character", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ULPawnExtensionComponent> PawnExtComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lyra|Character", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ULHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "L|Character", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ULCameraComponent> CameraComponent;
};
