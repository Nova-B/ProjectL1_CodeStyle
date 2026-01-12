// Copyright Epic Games, Inc. All Rights Reserved.

#include "Character/LTitanCharacter.h"
#include "Component/LHookComponent.h"
#include "Component/LTitanMovementComponent.h"
#include "CableComponent.h"
#include "Components/CapsuleComponent.h"
#include "Item/Managers/LTInventoryManagerComponent.h"

ALTitanCharacter::ALTitanCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<ULTitanMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	// Hook Component
	HookComponent = CreateDefaultSubobject<ULHookComponent>(TEXT("HookComponent"));

	// Capsule collision size
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	// Controller rotation settings
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Character movement settings
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.0f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;

	// Cable Components for rope visualization
	RightCableComponent = CreateDefaultSubobject<UCableComponent>(TEXT("RightCableComponent"));
	RightCableComponent->SetupAttachment(RootComponent);
	RightCableComponent->SetVisibility(false);

	LeftCableComponent = CreateDefaultSubobject<UCableComponent>(TEXT("LeftCableComponent"));
	LeftCableComponent->SetupAttachment(RootComponent);
	LeftCableComponent->SetVisibility(false);
}

void ALTitanCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Initialize cable positions to hook socket locations
	if (GetMesh())
	{
		RightCableComponent->SetWorldLocation(GetMesh()->GetSocketLocation(ULHookComponent::RightHookSocketName));
		LeftCableComponent->SetWorldLocation(GetMesh()->GetSocketLocation(ULHookComponent::LeftHookSocketName));
	}
}

ULTitanMovementComponent* ALTitanCharacter::GetTitanMovementComponent() const
{
	return Cast<ULTitanMovementComponent>(GetCharacterMovement());
}

ULTInventoryManagerComponent* ALTitanCharacter::GetInventoryManager() const
{
	return FindComponentByClass<ULTInventoryManagerComponent>();
}

void ALTitanCharacter::FireHook(bool bIsRightHook)
{
	if (HookComponent)
	{
		HookComponent->FireHook(bIsRightHook);
	}
}

void ALTitanCharacter::ReleaseHook(bool bIsRightHook)
{
	if (HookComponent)
	{
		HookComponent->StartReleaseHook(bIsRightHook);
	}
}

void ALTitanCharacter::PrintInventory()
{
	if (ULTInventoryManagerComponent* InventoryComp = FindComponentByClass<ULTInventoryManagerComponent>())
	{
		InventoryComp->PrintInventory();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTitanCharacter] LTInventoryManagerComponent not found"));
	}
}

void ALTitanCharacter::PrintGrid()
{
	if (ULTInventoryManagerComponent* InventoryComp = FindComponentByClass<ULTInventoryManagerComponent>())
	{
		InventoryComp->PrintGrid();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[LTitanCharacter] LTInventoryManagerComponent not found"));
	}
}

ULTItemInstance* ALTitanCharacter::AddItemToInventory(TSubclassOf<ULTItemTemplate> TemplateClass, ELTItemRarity Rarity, int32 Count)
{
	if (ULTInventoryManagerComponent* InventoryComp = FindComponentByClass<ULTInventoryManagerComponent>())
	{
		return InventoryComp->AddItem(TemplateClass, Rarity, Count);
	}

	UE_LOG(LogTemp, Warning, TEXT("[LTitanCharacter] LTInventoryManagerComponent not found"));
	return nullptr;
}
