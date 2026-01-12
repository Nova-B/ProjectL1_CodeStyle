// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LTElectricField.generated.h"

class UStaticMeshComponent;

/**
 * 자기장 Actor
 * 시각적으로 자기장 영역을 표현하며, 네트워크 리플리케이션을 지원합니다.
 */
UCLASS()
class L1_API ALTElectricField : public AActor
{
	GENERATED_BODY()

public:
	ALTElectricField(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void BeginPlay() override;

public:
	// 메시 컴포넌트 반환
	UStaticMeshComponent* GetMeshComponent() const { return MeshComponent; }

private:
	// 자기장 시각적 표현을 위한 메시 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ElectricField", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> MeshComponent;
};
