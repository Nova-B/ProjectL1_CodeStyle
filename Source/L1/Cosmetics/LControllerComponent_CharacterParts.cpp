// Fill out your copyright notice in the Description page of Project Settings.


#include "LControllerComponent_CharacterParts.h"
#include "LPawnComponent_CharacterParts.h"
#include "LCharacterPartTypes.h"

ULControllerComponent_CharacterParts::ULControllerComponent_CharacterParts(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ULControllerComponent_CharacterParts::BeginPlay()
{
	Super::BeginPlay();

	// Listen for pawn possession changed events
	if (HasAuthority())
	{
		if (AController* OwningController = GetController<AController>())
		{
			OwningController->OnPossessedPawnChanged.AddDynamic(this, &ThisClass::OnPossessedPawnChanged);

			if (APawn* ControlledPawn = GetPawn<APawn>())
			{
				OnPossessedPawnChanged(nullptr, ControlledPawn);
			}
		}
	}
}

void ULControllerComponent_CharacterParts::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	RemoveAllCharacterParts();
	Super::EndPlay(EndPlayReason);
}

void ULControllerComponent_CharacterParts::AddCharacterPart(const FLCharacterPart& NewPart)
{
	//블루프린트 확장성을 위한 함수
	AddCharacterPartInternal(NewPart);
}

ULPawnComponent_CharacterParts* ULControllerComponent_CharacterParts::GetPawnCustomizer() const
{
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		return ControlledPawn->FindComponentByClass<ULPawnComponent_CharacterParts>();
	}
	return nullptr;
}

void ULControllerComponent_CharacterParts::OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	// Remove from the old pawn
	if (ULPawnComponent_CharacterParts* OldCustomizer = OldPawn ? OldPawn->FindComponentByClass<ULPawnComponent_CharacterParts>() : nullptr)
	{
		for (FLControllerCharacterPartEntry& Entry : CharacterParts)
		{
			OldCustomizer->RemoveCharacterPart(Entry.Handle);
			Entry.Handle.Reset();
		}
	}

	// Apply to the new pawn
	if (ULPawnComponent_CharacterParts* NewCustomizer = NewPawn ? NewPawn->FindComponentByClass<ULPawnComponent_CharacterParts>() : nullptr)
	{
		for (FLControllerCharacterPartEntry& Entry : CharacterParts)
		{
			// Don't readd if it's already there, this can get called with a null oldpawn
			//if (!Entry.Handle.IsValid() && Entry.Source != ECharacterPartSource::NaturalSuppressedViaCheat)
			{
				Entry.Handle = NewCustomizer->AddCharacterPart(Entry.Part);
			}
		}
	}
}

void ULControllerComponent_CharacterParts::AddCharacterPartInternal(const FLCharacterPart& NewPart)
{
	//최적화용 AddDefaulted_GetRef 
	//구조체 생성하지 않고 배열 크기만큼 더한 위치에 바로 참조를 얻어옴 -> 복사연산X
	FLControllerCharacterPartEntry& NewEntry = CharacterParts.AddDefaulted_GetRef();
	NewEntry.Part = NewPart;

	if (ULPawnComponent_CharacterParts* PawnCustomizer = GetPawnCustomizer())
	{
		NewEntry.Handle = PawnCustomizer->AddCharacterPart(NewPart);
	}
}

void ULControllerComponent_CharacterParts::RemoveAllCharacterParts()
{
	if (ULPawnComponent_CharacterParts* PawnCustomizer = GetPawnCustomizer())
	{
		for (FLControllerCharacterPartEntry& Entry : CharacterParts)
		{
			PawnCustomizer->RemoveCharacterPart(Entry.Handle);
		}
	}

	CharacterParts.Reset();
}
