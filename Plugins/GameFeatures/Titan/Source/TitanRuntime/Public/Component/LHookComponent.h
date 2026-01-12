// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LHookComponent.generated.h"

class ALTitanCharacter;
class ALHookActor;
class UCableComponent;

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBeginHooked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReleasedHook, bool, bIsRight);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnNoLongerHooked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnReceiveHookLocation, bool, bIsRight, const FVector&, HookLocation, const FVector&, AttractionLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHookBlockPointFound, bool, bIsRight, const FVector&, BlockLocation, const FVector&, BlockNormal);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHookBlockPointRemoved, bool, bIsRight);

/**
 * ULHookComponent - Dual hook management component
 * Handles firing, releasing, smart aim, and block point tracking for grappling hooks
 */
UCLASS(Blueprintable, Meta = (BlueprintSpawnableComponent))
class TITANRUNTIME_API ULHookComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULHookComponent();

	// Socket Names
	static FName LeftHookSocketName;
	static FName RightHookSocketName;

	// Constants
	static constexpr float HookTraceLength = 10000.f;
	static constexpr float HookRopeWallDistance = 3.f;

	//~ Delegates
	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnBeginHooked OnBeginHooked;

	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnReleasedHook OnReleasedHook;

	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnNoLongerHooked OnNoLongerHooked;

	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnReceiveHookLocation OnReceiveHookLocation;

	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnHookBlockPointFound OnHookBlockPointFound;

	UPROPERTY(BlueprintAssignable, Category = "Titan|Hook")
	FOnHookBlockPointRemoved OnHookBlockPointRemoved;

	//~ Public Interface
	UFUNCTION(BlueprintCallable, Category = "Titan|Hook")
	void FireHook(bool bIsRight);

	UFUNCTION(BlueprintCallable, Category = "Titan|Hook")
	void StartReleaseHook(bool bIsRight);

	UFUNCTION(BlueprintCallable, Category = "Titan|Hook")
	void SetSmartAiming(bool bEnable);

	//~ Getters
	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool IsHooked() const { return LeftHookActor != nullptr || RightHookActor != nullptr; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool IsRightHookAttached() const { return bIsRightHookAttached; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool IsLeftHookAttached() const { return bIsLeftHookAttached; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool IsSmartAiming() const { return bIsSmartAiming; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool IsFoundLeftSmartAim() const { return bIsSmartAiming && bIsFoundLeftSmartAim; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool IsFoundRightSmartAim() const { return bIsSmartAiming && bIsFoundRightSmartAim; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	FVector GetLeftSmartAimLocation() const { return LeftSmartAimLocation; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	FVector GetRightSmartAimLocation() const { return RightSmartAimLocation; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	TArray<FVector> GetRightHookPoints() const { return RightHookPoints; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	TArray<FVector> GetLeftHookPoints() const { return LeftHookPoints; }

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool GetCurrentHookAttractionLocation(FVector& OutAttractionLocation) const;

	UFUNCTION(BlueprintPure, Category = "Titan|Hook")
	bool GetHookLocation(FVector& OutHookLocation) const;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	//~ Configuration
	UPROPERTY(EditDefaultsOnly, Category = "Hook")
	TSubclassOf<ALHookActor> HookActorClass;

	UPROPERTY(EditDefaultsOnly, Category = "SmartAim")
	FRotator LeftSmartAimRotation = FRotator(0.f, -11.f, 0.f);

	UPROPERTY(EditDefaultsOnly, Category = "SmartAim")
	FRotator RightSmartAimRotation = FRotator(0.f, 11.f, 0.f);

	//~ State
	bool bIsRightHookAttached = false;
	bool bIsLeftHookAttached = false;
	bool bIsSmartAiming = false;
	bool bWantRightHook = false;
	bool bWantLeftHook = false;

	//~ Smart Aim
	FVector LeftSmartAimLocation = FVector::ZeroVector;
	FVector RightSmartAimLocation = FVector::ZeroVector;
	bool bIsFoundLeftSmartAim = false;
	bool bIsFoundRightSmartAim = false;

	//~ Hook Actors
	UPROPERTY()
	TObjectPtr<ALHookActor> RightHookActor;

	UPROPERTY()
	TObjectPtr<ALHookActor> LeftHookActor;

	//~ Hook Points
	TArray<FVector> RightHookPoints;
	TArray<FVector> LeftHookPoints;
	TArray<FVector> RightHookPointNormals;
	TArray<FVector> LeftHookPointNormals;
	TArray<FVector> RightHookEdgeTangent;
	TArray<FVector> LeftHookEdgeTangent;

	//~ Cached
	UPROPERTY()
	TWeakObjectPtr<ALTitanCharacter> CachedOwnerCharacter;

	//~ Internal Functions
	ALTitanCharacter* GetOwnerCharacter();
	bool GetHookLocationOrBlockPoint(bool bIsRight, FVector& OutLocation) const;
	void SetCableCompVisibility(bool bIsRight, bool bIsVisible);

	//~ Hook Point Management
	UFUNCTION()
	void HandleReceiveHookLocation(bool bIsRight, const FVector& HookLocation, const FVector& AttractionLocation);

	void AddHookPoint(bool bIsRight, const FVector& HookLocation, const FVector& AttractionLocation);

	UFUNCTION()
	void OnEndReleaseHook(bool bIsRight);

	//~ Smart Aim
	void CalculateSmartAimLocation();
	bool TrySmartAimTrace(const FVector& SocketLocation, const FRotator& SmartAimRotation, FVector& OutHitLocation);

	//~ Block Point
	void CheckHookBlockPoint();
	void CheckHookBlockPointForSide(bool bIsRight);
	void ProcessBlockPointDetection(bool bIsRight, const FName& SocketName);
	void AddBlockPointInfo(bool bIsRight, const FVector& BlockLocation, const FVector& BlockNormal, const FVector& EdgeTangent);
	void AddBlockPoint(bool bIsRight, const FVector& BlockLocation);
	void RemoveLastBlockPoint(bool bIsRight);
	void TryRemoveObsoleteBlockPoint(bool bIsRight, const FName& SocketName);
};
