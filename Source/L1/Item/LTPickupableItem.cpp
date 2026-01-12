// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTPickupableItem.h"
#include "LTItemTemplate.h"
#include "Managers/LTInventoryManagerComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTPickupableItem)

ALTPickupableItem::ALTPickupableItem()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	// Scene Root 생성
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// Sphere Collision 생성
	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SphereCollision->SetSphereRadius(100.0f);
	SphereCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SphereCollision->SetupAttachment(SceneRoot);

	// Mesh Component 생성
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SceneRoot);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ALTPickupableItem::BeginPlay()
{
	Super::BeginPlay();

	// 오버랩 이벤트 바인딩
	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ALTPickupableItem::OnSphereBeginOverlap);

	// Template에서 메시 로드
	if (ItemTemplateClass)
	{
		if (const ULTItemTemplate* Template = GetDefault<ULTItemTemplate>(ItemTemplateClass))
		{
			if (!Template->PickupableMesh.IsNull())
			{
				UStaticMesh* LoadedMesh = Template->PickupableMesh.LoadSynchronous();
				if (IsValid(LoadedMesh))
				{
					MeshComponent->SetStaticMesh(LoadedMesh);
				}
			}
		}
	}
}

void ALTPickupableItem::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsValid(OtherActor) || OtherActor == this)
	{
		return;
	}

	if (!ItemTemplateClass)
	{
		return;
	}

	// OtherActor에서 LTInventoryManagerComponent 찾기
	ULTInventoryManagerComponent* InventoryManager = OtherActor->FindComponentByClass<ULTInventoryManagerComponent>();
	if (!IsValid(InventoryManager))
	{
		return;
	}

	// 인벤토리에 아이템 추가 시도
	const int32 AddedCount = InventoryManager->TryAddItem(ItemTemplateClass, ItemRarity, StackCount);
	if (AddedCount > 0)
	{
		UE_LOG(LogTemp, Log, TEXT("[LTPickupableItem] %s picked up %d items by %s"),
			*GetName(), AddedCount, *OtherActor->GetName());

		ReduceStackCount(AddedCount);
	}
}

void ALTPickupableItem::ReduceStackCount(int32 Amount)
{
	StackCount = FMath::Max(0, StackCount - Amount);

	if (StackCount <= 0)
	{
		Destroy();
	}
}
