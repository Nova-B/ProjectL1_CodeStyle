// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CommonActivatableWidget.h"
#include "GameFeatureAction_WorldActionBase.h"
#include "UIExtensionSystem.h"

#include "GameFeatureAction_AddWidget.generated.h"

struct FWorldContext;
struct FComponentRequestHandle;

//PrimaryGameLayout에 LayoutHUD 추가 요청
USTRUCT()
struct FLHUDLayoutRequest
{
	GENERATED_BODY()

	// The layout widget to spawn
	// LayoutHUD class
	 
	//UGameFeatureAction_AddWidget::AddWidgets Push 메서드가 불리게 하기 위한 미션 2, Client Bundle에만 LayoutClass 추가하기
	// 중요!! 서버에서는 UI 로드가 필요없으니까 TSoftclasptr로 세팅한 것이다.
	// UPrimaryDataAsset::UpdateAssetBundleData 에서 리플렉션으로 메타데이터를 돌아보는데(UExperienceDefinition에서 호출)
	// GameFeature_AddWidget은 UObject이므로 InitializeAssetBundlesFromMetadata_Recursive의 
	// else if (const FObjectProperty* ObjectProperty = CastField<FObjectProperty>(Property))로직으로
	// 다시 내부로 리플렉션 돌며 FLHUDLayoutRequest, FLHUDElementEntry를 찾는다(USTRUCT로 지정한 이유)
	// 다시 내부를 도는데 여기서 UPROPERTY 인자들을 확인하고 
	// if (PropertyToSearch->HasMetaData(AssetBundlesName))과 const FString& BundleString = PropertyToSearch->GetMetaData(AssetBundlesName);에서
	// Client Bundle에 LayoutClass를 추가해준다
	// 이 과정 덕분에 Client에서만 UI widget들이 load된다

	//-> USTRUCT, UPROPERTY, Softclasptr, meta AssetBuncles 하나하나 이유가 있었다.
	UPROPERTY(EditAnywhere, Category = UI, meta = (AssetBundles = "Client"))
	TSoftClassPtr<UCommonActivatableWidget> LayoutClass;

	// The layer to insert the widget in
	// PrimaryGameLayout에 UCommonActivatableWidgetStack의 Tag
	UPROPERTY(EditAnywhere, Category = UI, meta = (Categories = "UI.Layer"))
	FGameplayTag LayerID;
};

//LayoutHUD에 위젯 추가 요청
USTRUCT()
struct FLHUDElementEntry
{
	GENERATED_BODY()

	// The widget to spawn
	// widget class
	UPROPERTY(EditAnywhere, Category = UI, meta = (AssetBundles = "Client"))
	TSoftClassPtr<UUserWidget> WidgetClass;

	// The slot ID where we should place this widget
	// LayoutHUD에 위치가 정해진 곳을 Tag로 정의해둠
	UPROPERTY(EditAnywhere, Category = UI)
	FGameplayTag SlotID;
};

/**
 * 
 */
UCLASS()
class L1_API UGameFeatureAction_AddWidget : public UGameFeatureAction_WorldActionBase
{
	GENERATED_BODY()

public:
	//~ Begin UGameFeatureAction interface
	virtual void OnGameFeatureDeactivating(FGameFeatureDeactivatingContext& Context) override;
	//~ End UGameFeatureAction interface
	
#if WITH_EDITORONLY_DATA
	//Runtime에서 BundleAsset 추가 -> Action들 추가
	virtual void AddAdditionalAssetBundleData(FAssetBundleData& AssetBundleData) override;
#endif
private:

	// LayoutHUD to add to the PrimaryGameLayout
	UPROPERTY(EditAnywhere, Category = UI, meta = (TitleProperty = "{LayerID} -> {LayoutClass}"))
	TArray<FLHUDLayoutRequest> Layout;

	// Widgets to add to the LayoutHUD
	UPROPERTY(EditAnywhere, Category = UI, meta = (TitleProperty = "{SlotID} -> {WidgetClass}"))
	TArray<FLHUDElementEntry> Widgets;

private:
	//GameFeatureSubsystem은 EngineSubsystem이라 PIE 환경에서 적절한 Instance를 구분하기 위한 구조체
	struct FPerContextData
	{
		TArray<TWeakObjectPtr<UCommonActivatableWidget>> LayoutsAdded;

		//Lyra에서 HUDElement는 UIExtension으로 관리된다
		TArray<FUIExtensionHandle> ExtensionHandles;
		TArray<TSharedPtr<FComponentRequestHandle>> ComponentRequests;
	};

	TMap<FGameFeatureStateChangeContext, FPerContextData> ContextData;



	//~ Begin UGameFeatureAction_WorldActionBase interface
	virtual void AddToWorld(const FWorldContext& WorldContext, const FGameFeatureStateChangeContext& ChangeContext) override;
	//~ End UGameFeatureAction_WorldActionBase interface

	void HandleActorExtension(AActor* Actor, FName EventName, FGameFeatureStateChangeContext ChangeContext);

	void AddWidgets(AActor* Actor, FPerContextData& ActiveData);
	void RemoveWidgets(AActor* Actor, FPerContextData& ActiveData);
};
