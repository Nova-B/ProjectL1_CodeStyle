// Fill out your copyright notice in the Description page of Project Settings.


#include "LUserFacingExperienceDefinition.h"
#include "CommonUserSubsystem.h"

UCommoneSession_HostSessionRequest* ULUserFacingExperienceDefinition::CreateHostSessionRequest() const
{
    const FString ExperienceName = ExperienceID.PrimaryAssetName.ToString();

	UCommoneSession_HostSessionRequest* Request = NewObject<UCommoneSession_HostSessionRequest>();
	Request->MapID = MapID;
	Request->ExtraArgs.Add(TEXT("Experience"), ExperienceName);

	//텔레포트 BP에서 생성 직후 1tick 내에 바로 실행되므로 GC에 안 걸림
	//몇 틱 이후에 사용한다면 dangling pointer가 될 수 있음

    return Request;
}
