// Fill out your copyright notice in the Description page of Project Settings.


#include "LPawnComponent_CharacterParts.h"
#include "LCosmeticAnimationTypes.h"
#include "GameFramework/Character.h"
#include "GameplayTagAssetInterface.h"


FLCharacterPartHandle FLCharacterPartList::AddEntry(FLCharacterPart NewPart)
{
	//PawnComponent의 CharacterPartList가 PartHandle을 관리, 이를 ControllerComponent_CharacterParts에 전달
	FLCharacterPartHandle Result;
	Result.PartHandle = PartHandleCounter++;

	if (ensure(OwnerComponent && OwnerComponent->GetOwner() && OwnerComponent->GetOwner()->HasAuthority()))
	{
		//최적화 용 AddDefaulted_GetRef
		FLAppliedCharacterPartEntry& NewEntry = Entries.AddDefaulted_GetRef();
		NewEntry.Part = NewPart;
		NewEntry.PartHandle = Result.PartHandle;

		//SpawnActorForEntry에서 Actor 생성 및 부착
		if (SpawnActorForEntry(NewEntry))
		{
			//Owner(Pawn)의 SkeletalMeshComponent에 Animation, Physics를 Re-Initialize
			OwnerComponent->BroadcastChanged();
		}
	}

	return Result;
}

void FLCharacterPartList::RemoveEntry(FLCharacterPartHandle Handle)
{
	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FLAppliedCharacterPartEntry& Entry = *EntryIt;
		if (Entry.PartHandle == Handle.PartHandle)
		{
			const bool bDestroyedActor = DestroyActorForEntry(Entry);
			/*EntryIt.RemoveCurrent();
			MarkArrayDirty();

			if (bDestroyedActor && ensure(OwnerComponent)
			{
				OwnerComponent->BroadcastChanged();
			}*/

			break;
		}
	}
}

FGameplayTagContainer FLCharacterPartList::CollectCombinedTags() const
{
	FGameplayTagContainer Result;

	for (const FLAppliedCharacterPartEntry& Entry : Entries)
	{
		if (Entry.SpawnedComponent != nullptr)
		{
			if (IGameplayTagAssetInterface* TagInterface = Cast<IGameplayTagAssetInterface>(Entry.SpawnedComponent->GetChildActor()))
			{
				TagInterface->GetOwnedGameplayTags(/*inout*/ Result);
			}
		}
	}

	return Result;
}

bool FLCharacterPartList::SpawnActorForEntry(FLAppliedCharacterPartEntry& Entry)
{	
	//주목!! Spawn함수를 사용하지 않음
	bool bCreatedAnyActors = false;

	if (ensure(OwnerComponent))
	{
		if (Entry.Part.PartClass != nullptr)
		{
			UWorld* World = OwnerComponent->GetWorld();

			if (USceneComponent* ComponentToAttachTo = OwnerComponent->GetSceneComponentToAttachTo())
			{	
				//SocketName이 없으면 Root에 붙임
				//실제 라이라에서도 이 변수는 사용 안함. 그러나 예외상황에 필요할 수 있음
				const FTransform SpawnTransform = ComponentToAttachTo->GetSocketTransform(Entry.Part.SocketName);


				//액터를 액터에 붙일 것이기 때문에 ChildActorComponent 사용
				//OwnerComponent->GetOwner() = Pawn
				UChildActorComponent* PartComponent = NewObject<UChildActorComponent>(OwnerComponent->GetOwner());
				PartComponent->SetupAttachment(ComponentToAttachTo, Entry.Part.SocketName);
				//컨트롤러가 메타 데이터를 들고 있었던 이유!
				PartComponent->SetChildActorClass(Entry.Part.PartClass);
				//RegisterComponent 시 RenderWorld인 FScene에 변경 내용을 전달 혹은 생성한다
				//언리얼 World에는 멀티스레드를 위해 Data관리 World, Render관리 World로 나뉘어져 있음
				PartComponent->RegisterComponent();

				if (AActor* SpawnedActor = PartComponent->GetChildActor())
				{
					// Set up a direct tick dependency to work around the child actor component not providing one
					if (USceneComponent* SpawnedRootComponent = SpawnedActor->GetRootComponent())
					{
						//TickPrerequisiteComponent는 Tick을 호출하기 전에 먼저 호출해야 하는 컴포넌트를 지정
						//이 경우, SpawnedRootComponent가 ComponentToAttachTo보다 먼저 호출되도록 설정함
						SpawnedRootComponent->AddTickPrerequisiteComponent(ComponentToAttachTo);
					}
				}

				Entry.SpawnedComponent = PartComponent;
				bCreatedAnyActors = true;
			}
		}
	}

	return bCreatedAnyActors;
}

bool FLCharacterPartList::DestroyActorForEntry(FLAppliedCharacterPartEntry& Entry)
{
	bool bDestroyedAnyActors = false;

	if (Entry.SpawnedComponent != nullptr)
	{
		Entry.SpawnedComponent->DestroyComponent();
		Entry.SpawnedComponent = nullptr;
		bDestroyedAnyActors = true;
	}

	return bDestroyedAnyActors;
}

ULPawnComponent_CharacterParts::ULPawnComponent_CharacterParts(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer), CharacterPartList(this)
{
}

FLCharacterPartHandle ULPawnComponent_CharacterParts::AddCharacterPart(const FLCharacterPart& NewPart)
{
	return CharacterPartList.AddEntry(NewPart);
}

void ULPawnComponent_CharacterParts::RemoveCharacterPart(FLCharacterPartHandle Handle)
{
	CharacterPartList.RemoveEntry(Handle);
}

USkeletalMeshComponent* ULPawnComponent_CharacterParts::GetParentMeshComponent() const
{
	if (AActor* OwnerActor = GetOwner())
	{
		if (ACharacter* OwningCharacter = Cast<ACharacter>(OwnerActor))
		{
			if (USkeletalMeshComponent* MeshComponent = OwningCharacter->GetMesh())
			{
				return MeshComponent;
			}
		}
	}

	return nullptr;
}

USceneComponent* ULPawnComponent_CharacterParts::GetSceneComponentToAttachTo() const
{
	if (USkeletalMeshComponent* MeshComponent = GetParentMeshComponent())
	{
		return MeshComponent;
	}
	else if (AActor* OwnerActor = GetOwner())
	{
		return OwnerActor->GetRootComponent();
	}
	else
	{
		return nullptr;
	}
}

FGameplayTagContainer ULPawnComponent_CharacterParts::GetCombinedTags(FGameplayTag RequiredPrefix) const
{
	FGameplayTagContainer Result = CharacterPartList.CollectCombinedTags();
	if (RequiredPrefix.IsValid())
	{
		return Result.Filter(FGameplayTagContainer(RequiredPrefix));
	}
	else
	{
		return Result;
	}
}

void ULPawnComponent_CharacterParts::BroadcastChanged()
{
	const bool bReinitPose = true;

	// Check to see if the body type has changed
	if (USkeletalMeshComponent* MeshComponent = GetParentMeshComponent())
	{
		// Determine the mesh to use based on cosmetic part tags
		const FGameplayTagContainer MergedTags = GetCombinedTags(FGameplayTag());
		USkeletalMesh* DesiredMesh = BodyMeshes.SelectBestBodyStyle(MergedTags);

		// Apply the desired mesh (this call is a no-op if the mesh hasn't changed)
		MeshComponent->SetSkeletalMesh(DesiredMesh, /*bReinitPose=*/ bReinitPose);

		// Apply the desired physics asset if there's a forced override independent of the one from the mesh
		if (UPhysicsAsset* PhysicsAsset = BodyMeshes.ForcedPhysicsAsset)
		{
			MeshComponent->SetPhysicsAsset(PhysicsAsset, /*bForceReInit=*/ bReinitPose);
		}
	}
}

