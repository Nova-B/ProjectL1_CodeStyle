// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "LTItemFragment.generated.h"

class ULTItemInstance;

/**
 * ULTItemFragment
 * 아이템의 모듈화된 기능을 정의하는 프래그먼트 베이스 클래스
 *
 * DefaultToInstanced: 에디터에서 인스턴스로 생성됨
 * EditInlineNew: 에디터에서 인라인으로 편집 가능
 * Abstract: 직접 인스턴스화 불가, 상속해서 사용
 */
UCLASS(DefaultToInstanced, EditInlineNew, Abstract)
class L1_API ULTItemFragment : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * 아이템 인스턴스가 생성될 때 호출되는 콜백
	 * 파생 클래스에서 오버라이드하여 인스턴스별 초기화 수행
	 * @param Instance 생성된 아이템 인스턴스
	 */
	virtual void OnInstanceCreated(ULTItemInstance* Instance) const { }
};
