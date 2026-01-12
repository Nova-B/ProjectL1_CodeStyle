// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LHookRope.generated.h"

class USplineMeshComponent;
class ULHookComponent;
class USceneComponent;

/**
 * ALHookRope - Rope visualization actor for hooks
 * Uses SplineMesh to render rope between hook points
 */
UCLASS()
class TITANRUNTIME_API ALHookRope : public AActor
{
	GENERATED_BODY()

public:
	ALHookRope();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	//~ Public Interface
	void SetRopeTransform(const FVector& StartLocation, const FVector& EndLocation);
	void SetIsRight(bool bInIsRight);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	TObjectPtr<USplineMeshComponent> SplineMeshComponent;

private:
	ULHookComponent* GetHookComponent() const;

	UFUNCTION()
	void HandleHookReleased(bool bInIsRight);

	bool bIsRight = false;
};
