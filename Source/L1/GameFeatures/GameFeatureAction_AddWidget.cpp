// Fill out your copyright notice in the Description page of Project Settings.


#include "GameFeatures/GameFeatureAction_AddWidget.h"
#include "Components/GameFrameworkComponentManager.h"
#include "GameFeaturesSubsystemSettings.h"

#include "UI/LHUD.h"
#include "UIExtensionSystem.h"
#include "CommonUIExtensions.h"

#include "LLogChannels.h"


void UGameFeatureAction_AddWidget::OnGameFeatureDeactivating(FGameFeatureDeactivatingContext& Context)
{
	Super::OnGameFeatureDeactivating(Context);
}

#if WITH_EDITORONLY_DATA
void UGameFeatureAction_AddWidget::AddAdditionalAssetBundleData(FAssetBundleData& AssetBundleData)
{
	for (const FLHUDElementEntry& Entry : Widgets)
	{
		AssetBundleData.AddBundleAsset(UGameFeaturesSubsystemSettings::LoadStateClient, Entry.WidgetClass.ToSoftObjectPath().GetAssetPath());
	}
}
#endif

void UGameFeatureAction_AddWidget::AddToWorld(const FWorldContext& WorldContext, const FGameFeatureStateChangeContext& ChangeContext)
{
	UWorld* World = WorldContext.World();
	UGameInstance* GameInstance = WorldContext.OwningGameInstance;
	FPerContextData& ActiveData = ContextData.FindOrAdd(ChangeContext);

	if ((GameInstance != nullptr) && (World != nullptr) && World->IsGameWorld())
	{
		if (UGameFrameworkComponentManager* ComponentManager = UGameInstance::GetSubsystem<UGameFrameworkComponentManager>(GameInstance))
		{
			TSoftClassPtr<AActor> HUDActorClass = ALHUD::StaticClass();

			TSharedPtr<FComponentRequestHandle> ExtensionRequestHandle = ComponentManager->AddExtensionHandler(
				HUDActorClass,
				UGameFrameworkComponentManager::FExtensionHandlerDelegate::CreateUObject(this, &ThisClass::HandleActorExtension, ChangeContext));
			ActiveData.ComponentRequests.Add(ExtensionRequestHandle);
		}
	}
}

void UGameFeatureAction_AddWidget::HandleActorExtension(AActor* Actor, FName EventName, FGameFeatureStateChangeContext ChangeContext)
{
	FPerContextData& ActiveData = ContextData.FindOrAdd(ChangeContext);
	if ((EventName == UGameFrameworkComponentManager::NAME_ExtensionRemoved) || (EventName == UGameFrameworkComponentManager::NAME_ReceiverRemoved))
	{
		RemoveWidgets(Actor, ActiveData);
	}
	else if ((EventName == UGameFrameworkComponentManager::NAME_ExtensionAdded) || (EventName == UGameFrameworkComponentManager::NAME_GameActorReady))
	{
		AddWidgets(Actor, ActiveData);
	}
}

void UGameFeatureAction_AddWidget::AddWidgets(AActor* Actor, FPerContextData& ActiveData)
{
	ALHUD* HUD = CastChecked<ALHUD>(Actor);

	if (!HUD->GetOwningPlayerController())
	{
		UE_LOG(LCustom, Error, TEXT("ALHUD %s does not have an OwningPlayerController set!"), *HUD->GetName());
		return;
	}

	//HUD를 통해 LocalPlayer를 가져온다
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(HUD->GetOwningPlayerController()->Player))
	{
		//보통 Layout은 하나만 들어가 있긴 하지만 순회한다
		//게임 창이 별도로 나눠지는 상황이 아니면 Layout은 보통 한개
		for (const FLHUDLayoutRequest& Entry : Layout)
		{
			//PushContentToLayer_ForPlayer가 호출되지 않는 이유는 Entry.LayoutClass가 SoftObjectPtr이며
			//한번도 Load 된적이 없기 때문이다.
			//그렇다면 여기서 LoadSynchronous를 호출하면 간단하게 해결되지만
			//문제는 이것이다.
			//Action은 서버도 들고 있는데, 서버에서 굳이 UI Class를 들고 있을 이유가 없다.
			//즉 Client일 때만 해당 LayoutClass를 AssetManager에서 로드 대상이라고 알려주고 싶다.
			//UGameFeatureAction_AddWidget::AddWidgets Push 메서드가 불리게 하기 위한 미션 시작

			if (TSubclassOf<UCommonActivatableWidget> ConcreteWidgetClass = Entry.LayoutClass.Get())
			{
				//내부적으로 GameUIManagerSubsystem->UIPolicy->PrimaryDataAsset에 LayoutHUD 등록하고 장착까지 진행
				//HUDLayout이 생성되며 내부에 존재하는 ExtensionPoint가 생성되며 Rebuild될 것(ExtensionPoint가 등록됨)
				ActiveData.LayoutsAdded.Add(UCommonUIExtensions::PushContentToLayer_ForPlayer(LocalPlayer, Entry.LayerID, ConcreteWidgetClass));
			}
		}

		//Widgets를 순회하며 UIExtensionSubsystem -> ExtensionList -> UIExtension
		//장착까지는 없고 Subsystem에 UIExtension을 등록하기만 한다. -> NotifyExtensionPointsOfExtension의 추가로 생성까지 진행됨
		UUIExtensionSubsystem* ExtensionSubsystem = HUD->GetWorld()->GetSubsystem<UUIExtensionSubsystem>();
		for (const FLHUDElementEntry& Entry : Widgets)
		{
			ActiveData.ExtensionHandles.Add(ExtensionSubsystem->RegisterExtensionAsWidgetForContext(Entry.SlotID, LocalPlayer, Entry.WidgetClass.Get(), -1));
		}
	}
}

void UGameFeatureAction_AddWidget::RemoveWidgets(AActor* Actor, FPerContextData& ActiveData)
{
	ALHUD* HUD = CastChecked<ALHUD>(Actor);

	// Only unregister if this is the same HUD actor that was registered, there can be multiple active at once on the client

	//PrimaryGameUI에 등록된 LayerHUD를 순회하며 비활성화
	for (TWeakObjectPtr<UCommonActivatableWidget>& AddedLayout : ActiveData.LayoutsAdded)
	{
		if (AddedLayout.IsValid())
		{
			AddedLayout->DeactivateWidget();
		}
	}

	//UIExtension을 순회하며 Unregister
	for (FUIExtensionHandle& Handle : ActiveData.ExtensionHandles)
	{
		Handle.Unregister();
	}
	ActiveData.ExtensionHandles.Reset();
	
}
