// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/GameStateComponent.h"
#include "GameplayEffectTypes.h"
#include "LTElectricFieldPhaseData.h"
#include "LTElectricFieldManagerComponent.generated.h"

class ALTElectricField;
class ALCharacter;
class UGameplayEffect;

/**
 * 자기장 시스템 관리 컴포넌트
 * GameState에 부착되어 자기장의 페이즈 진행, 축소 로직, 플레이어 데미지를 처리합니다.
 */
UCLASS()
class L1_API ULTElectricFieldManagerComponent : public UGameStateComponent
{
	GENERATED_BODY()

public:
	ULTElectricFieldManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 자기장 시스템 초기화
	UFUNCTION(BlueprintCallable, Category = "ElectricField")
	void Initialize();

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	// 서버 로직 실행 가능 여부 (DedicatedServer 또는 Standalone)
	bool CanRunServerLogic() const;

	// 다음 페이즈 설정
	bool SetupNextElectricFieldPhase();

	// 모든 데미지 이펙트 제거
	void RemoveAllDamageEffects();

	// 플레이어 데미지 처리
	void ProcessPlayerDamage();

public:
	// UI에 다음 자기장 표시 여부
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "ElectricField")
	bool bShouldShow = false;

	// 다음 페이즈 반경
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "ElectricField")
	float TargetPhaseRadius = 0.f;

	// 다음 페이즈 중심점
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "ElectricField")
	FVector TargetPhasePosition = FVector::ZeroVector;

	// 남은 시간 (초)
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "ElectricField")
	int32 RemainTimeSeconds = 0;

	// 자기장 Actor 참조
	UPROPERTY(BlueprintReadOnly, Category = "ElectricField")
	TObjectPtr<ALTElectricField> ElectricFieldActor;

private:
	// 현재 페이즈 인덱스
	int32 CurrentPhaseIndex = 0;

	// 현재 페이즈 상태
	ELTElectricFieldState CurrentPhaseState = ELTElectricFieldState::Break;

	// 현재 페이즈 엔트리
	FLTElectricFieldPhaseEntry CurrentPhaseEntry;

	// 시작 페이즈 반경
	float StartPhaseRadius = 0.f;

	// 시작 페이즈 위치
	FVector StartPhasePosition = FVector::ZeroVector;

	// 남은 시간 (float)
	float RemainTime = 0.f;

	// 자기장 외부 플레이어 및 데미지 핸들 매핑
	UPROPERTY()
	TMap<TWeakObjectPtr<ALCharacter>, FActiveGameplayEffectHandle> OutsideCharacters;

	// 페이즈 데이터 캐시
	UPROPERTY()
	TObjectPtr<const ULTElectricFieldPhaseData> CachedPhaseData;

	// 데미지 GameplayEffect 클래스 캐시
	UPROPERTY()
	TSubclassOf<UGameplayEffect> CachedDamageEffectClass;
};
