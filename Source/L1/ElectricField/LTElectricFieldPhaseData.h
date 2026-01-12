// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LTElectricFieldPhaseData.generated.h"

/**
 * 자기장 상태 열거형
 */
UENUM(BlueprintType)
enum class ELTElectricFieldState : uint8
{
	Break,   // 대기 상태
	Notice,  // 예고 상태 (다음 축소 위치 표시)
	Shrink,  // 축소 진행 중
	End,     // 종료
};

/**
 * 자기장 페이즈 엔트리 구조체
 */
USTRUCT(BlueprintType)
struct FLTElectricFieldPhaseEntry
{
	GENERATED_BODY()

	// 목표 반경
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TargetRadius = 0.f;

	// 대기 시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BreakTime = 0.f;

	// 예고 시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NoticeTime = 0.f;

	// 축소 시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShrinkTime = 0.f;
};

/**
 * 자기장 페이즈 데이터 에셋
 */
UCLASS(BlueprintType, Const)
class L1_API ULTElectricFieldPhaseData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// 특정 인덱스의 페이즈 엔트리 반환
	UFUNCTION(BlueprintCallable, Category = "ElectricField")
	FLTElectricFieldPhaseEntry GetPhaseEntry(int32 Index) const;

	// 유효한 페이즈 인덱스인지 확인
	UFUNCTION(BlueprintCallable, Category = "ElectricField")
	bool IsValidPhaseIndex(int32 Index) const;

	// 총 페이즈 개수 반환
	UFUNCTION(BlueprintCallable, Category = "ElectricField")
	int32 GetPhaseCount() const;

private:
	// 페이즈 엔트리 배열
	UPROPERTY(EditDefaultsOnly, Category = "ElectricField")
	TArray<FLTElectricFieldPhaseEntry> PhaseEntries;
};
