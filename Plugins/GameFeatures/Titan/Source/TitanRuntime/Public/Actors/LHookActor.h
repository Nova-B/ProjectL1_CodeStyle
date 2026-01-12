// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "LHookActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHookReturnFinish, bool, bIsRight);

class UStaticMeshComponent;
class UProjectileMovementComponent;
class USphereComponent;
class ULHookComponent;
class ALHookRope;
class ACharacter;

/**
 * ALHookActor - Hook projectile actor
 * Handles hook firing, collision detection, and return behavior
 */
UCLASS()
class TITANRUNTIME_API ALHookActor : public AActor
{
	GENERATED_BODY()

public:
	ALHookActor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	//~ Public Interface
	void OnReleaseHook();
	void Initialize(bool bIsRight);
	bool CanFire() const;

	//~ Delegates
	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnHookReturnFinish OnHookReturnFinishDelegate;

private:
	//~ Components
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	TObjectPtr<USphereComponent> SphereComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

	//~ Hook Return
	UPROPERTY(EditDefaultsOnly, Category = "Hook")
	UCurveFloat* ReturnCurve = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Hook")
	float HookTimeoutDuration = 1.0f;

	FTimeline ReturnTimeline;
	FTimerHandle HookTimeoutTimerHandle;
	FVector ReleaseStartLocation;

	bool bIsFoundHookPoint = false;
	bool bIsReturning = false;
	bool bIsRightHook = false;

	//~ Rope
	UPROPERTY(EditDefaultsOnly, Category = "Rope")
	TSubclassOf<ALHookRope> RopeClass;

	TArray<ALHookRope*> RopeParts;

	//~ Cached
	UPROPERTY()
	TWeakObjectPtr<ULHookComponent> CachedHookComponent;

	UPROPERTY()
	TWeakObjectPtr<ACharacter> CachedOwnerCharacter;

	//~ Internal Functions
	UFUNCTION()
	void OnSphereComponentBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void SpawnRopeActor();
	void CheckHookTimeout();

	UFUNCTION()
	void HandleReturnProgress(float Value);

	ULHookComponent* GetHookComponent();
	ACharacter* GetOwnerCharacter();

	void BindTimelineFunctions();
	void BindEvents();

	//~ Block Point Handling
	UFUNCTION()
	void HandleNewBlockPoint(bool bInIsRight, const FVector& InLocation, const FVector& InNormal);

	UFUNCTION()
	void HandleBlockPointRemoved(bool bInIsRight);

	void UpdateRope();
};
