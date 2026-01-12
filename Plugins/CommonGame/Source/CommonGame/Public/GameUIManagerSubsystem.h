// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Subsystems/GameInstanceSubsystem.h"
#include "UObject/SoftObjectPtr.h"

#include "GameUIManagerSubsystem.generated.h"

class UGameUIPolicy;
class UObject;
class UCommonLocalPlayer;

/**
 * 
 */
UCLASS(Abstract, config = Game)
class COMMONGAME_API UGameUIManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UGameUIManagerSubsystem() {}

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	// override 함수가 false인 경우, Subsystem이 생성되지 않음
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	const UGameUIPolicy* GetCurrentUIPolicy() const { return CurrentPolicy; }
	UGameUIPolicy* GetCurrentUIPolicy() { return CurrentPolicy; }

	virtual void NotifyPlayerAdded(UCommonLocalPlayer* LocalPlayer);
	virtual void NotifyPlayerRemoved(UCommonLocalPlayer* LocalPlayer);
	virtual void NotifyPlayerDestroyed(UCommonLocalPlayer* LocalPlayer);

protected:
	void SwitchToPolicy(UGameUIPolicy* InPolicy);
	
private:
	//다른 매니저 컴포넌트와 마찬가지로 직접 관리하지 않고 UIPolicy가 제어함
	//UIPolicy는 Layout을 들고 있다
	//이런 구조의 이유는 Subsystem을 상속받아서 다양한 기능을 만들기에는 기존 Subsystem 기능과 함께 너무 복잡해지므로
	//별도의 객체(UIPolicy)를 따로 만들어서 이것을 상속받아 만드는 것이 낫다.
	UPROPERTY(Transient)
	TObjectPtr<UGameUIPolicy> CurrentPolicy = nullptr;

	UPROPERTY(config, EditAnywhere)
	TSoftClassPtr<UGameUIPolicy> DefaultUIPolicyClass;
};
