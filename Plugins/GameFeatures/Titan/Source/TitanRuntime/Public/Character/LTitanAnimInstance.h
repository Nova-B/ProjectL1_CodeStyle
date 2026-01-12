// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "LTitanAnimInstance.generated.h"

class ALTitanCharacter;
class ULHookComponent;
class ULTitanMovementComponent;

/**
 * ULTitanAnimInstance - AnimInstance for Titan characters with hook system
 * Provides animation state tracking for boosting and hook attachment
 */
UCLASS()
class TITANRUNTIME_API ULTitanAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	ULTitanAnimInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~ UAnimInstance Interface
	virtual void NativeBeginPlay() override;
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
	//~ End UAnimInstance Interface

protected:
	/** Get the owning Titan character */
	ALTitanCharacter* GetTitanCharacter();

	/** Get the hook component from the owner */
	ULHookComponent* GetHookComponent();

	/** Get the Titan movement component from the owner */
	ULTitanMovementComponent* GetTitanMovementComponent();

private:
	//~ Cached References
	TWeakObjectPtr<ALTitanCharacter> CachedCharacter = nullptr;
	TWeakObjectPtr<ULHookComponent> CachedHookComponent = nullptr;
	TWeakObjectPtr<ULTitanMovementComponent> CachedMovementComponent = nullptr;

protected:
	//~ Animation State - Boost
	/** Whether the character is currently boosting */
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Boost")
	bool bIsBoosting = false;

	//~ Animation State - Hook
	/** Whether the right hook is attached to a surface */
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Hook")
	bool bIsRightHookAttached = false;

	/** Whether the left hook is attached to a surface */
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Hook")
	bool bIsLeftHookAttached = false;

	/** Whether any hook is currently attached */
	UPROPERTY(BlueprintReadOnly, Category = "Animation|Hook")
	bool bIsHooked = false;
};
