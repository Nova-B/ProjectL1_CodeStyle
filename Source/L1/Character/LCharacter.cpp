// Fill out your copyright notice in the Description page of Project Settings.


#include "LCharacter.h"
#include "LPawnExtensionComponent.h"
#include "Camera/LCameraComponent.h"
#include "LHealthComponent.h"

#include "AbilitySystem/LAbilitySystemComponent.h"

ALCharacter::ALCharacter(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	// Avoid ticking characters if possible.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	PawnExtComponent = CreateDefaultSubobject<ULPawnExtensionComponent>(TEXT("PawnExtensionComponent"));

	CameraComponent = CreateDefaultSubobject<ULCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetRelativeLocation(FVector(-300.0f, 0.0f, 75.0f));

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	HealthComponent = CreateDefaultSubobject<ULHealthComponent>(TEXT("HealthComponent"));
}

UAbilitySystemComponent* ALCharacter::GetAbilitySystemComponent() const
{
	if (!IsValid(PawnExtComponent))
	{
		return nullptr;
	}

	//이런 상황 때문에 PawnExtComponent에서 SetPawnData 호출 시 AbilitySystemComponent를 캐싱해둔다.
	return PawnExtComponent->GetLAbilitySystemComponent();
}

// Called when the game starts or when spawned
void ALCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALCharacter::OnAbilitySystemInitialized()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	check(ASC);

	HealthComponent->InitializeWithAbilitySystem(ASC);
}

void ALCharacter::OnAbilitySystemUninitialized()
{
	HealthComponent->UninitializeFromAbilitySystem();
}

// Called to bind functionality to input
void ALCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	//PlayerController가 Possess를 호출한 뒤 호출되는 함수
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PawnExtComponent->SetupPlayerInputComponent();
}

