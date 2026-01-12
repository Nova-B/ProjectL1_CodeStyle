// Fill out your copyright notice in the Description page of Project Settings.


#include "CommonUserSubsystem.h"
#include "Engine/AssetManager.h"
#include "Engine/LocalPlayer.h"

FString UCommoneSession_HostSessionRequest::GetMapName() const
{
	//AssetManager를 통해 MapID를 통해 MapAssetData를 가져온다.
	//PackageName을 통해 Map 경로를 반환한다
	FAssetData MapAssetData;
	if (UAssetManager::Get().GetPrimaryAssetData(MapID, MapAssetData))
	{
		return MapAssetData.PackageName.ToString();
	}

	return FString();
}

FString UCommoneSession_HostSessionRequest::ConstructTravelURL() const
{
	FString CombinedExtraArgs;

	for (const auto& ExtraArg : ExtraArgs)
	{
		if (ExtraArg.Key.IsEmpty())
		{
			continue;
		}

		//언리얼 파싱 규칙에 따라 ?Key=Value로 구성된 문자열을 생성한다
		if (ExtraArg.Value.IsEmpty())
		{
			CombinedExtraArgs += FString::Printf(TEXT("?%s"), *ExtraArg.Key);
		}
		else
		{
			CombinedExtraArgs += FString::Printf(TEXT("?%s=%s"), *ExtraArg.Key, *ExtraArg.Value);
		}
	}

	return FString::Printf(TEXT("%s%s"), *GetMapName(), *CombinedExtraArgs);
}

void UCommonUserSubsystem::HostSession(APlayerController* HostingPlayer, UCommoneSession_HostSessionRequest* Request)
{
	ULocalPlayer* LocalPlayer = (HostingPlayer != nullptr) ? HostingPlayer->GetLocalPlayer() : nullptr;
	if (!LocalPlayer)
	{
		return;
	}

	//ClientTravel이란 함수도 존재 -> 다른 데디로 이동할 때 사용

	//Map Id와 ExtraArgs를 통해 URL을 생성하고 MapLoad를 시작
	GetWorld()->ServerTravel(Request->ConstructTravelURL());
}
