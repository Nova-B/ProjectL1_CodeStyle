// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/LHealthComponent.h"
#include "LLogChannels.h"

#include "AbilitySystem/Attributes/LHealthSet.h"
#include "AbilitySystem/LAbilitySystemComponent.h"


ULHealthComponent::ULHealthComponent(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
}

void ULHealthComponent::InitializeWithAbilitySystem(UAbilitySystemComponent* InASC)
{
	AActor* Owner = GetOwner();
	check(Owner);

	if (AbilitySystemComponent)
	{
		UE_LOG(LCustom, Error, TEXT("LHealthComponent: Health component for owner [%s] has already been initialized with an ability system."), *GetNameSafe(Owner));
		return;
	}

	AbilitySystemComponent = InASC;
	if(!AbilitySystemComponent)
	{
		UE_LOG(LCustom, Error, TEXT("LHealthComponent: Health component for owner [%s] has been initialized with a null ability system."), *GetNameSafe(Owner));
		return;
	}

	HealthSet = AbilitySystemComponent->GetSet<ULHealthSet>();
	if (!HealthSet)
	{
		UE_LOG(LCustom, Error, TEXT("LHealthComponent: Health component for owner [%s] has been initialized with an ability system that does not have a health set."), *GetNameSafe(Owner));
		return;
	}	

	// Register to listen for attribute changes.
	//HealthSet->OnHealthChanged.AddUObject(this, &ThisClass::HandleHealthChanged);
	//HealthSet->OnMaxHealthChanged.AddUObject(this, &ThisClass::HandleMaxHealthChanged);

	OnHealthChanged.Broadcast(this, HealthSet->GetHealth(), HealthSet->GetHealth(), nullptr);
	OnMaxHealthChanged.Broadcast(this, HealthSet->GetHealth(), HealthSet->GetHealth(), nullptr);
}

void ULHealthComponent::UninitializeFromAbilitySystem()
{
	/*if (HealthSet)
	{
		HealthSet->OnHealthChanged.RemoveAll(this);
		HealthSet->OnMaxHealthChanged.RemoveAll(this);
	}*/

	HealthSet = nullptr;
	AbilitySystemComponent = nullptr;
}

float ULHealthComponent::GetHealth() const
{
	return (HealthSet ? HealthSet->GetHealth() : 0.0f);
}

float ULHealthComponent::GetMaxHealth() const
{
	return (HealthSet ? HealthSet->GetMaxHealth() : 0.0f);
}

float ULHealthComponent::GetHealthNormalized() const
{
	if (HealthSet)
	{
		const float Health = HealthSet->GetHealth();
		const float MaxHealth = HealthSet->GetMaxHealth();

		return ((MaxHealth > 0.0f) ? (Health / MaxHealth) : 0.0f);
	}

	return 0.0f;
}

void ULHealthComponent::HandleHealthChanged(AActor* DamageInstigator, AActor* DamageCauser, const FGameplayEffectSpec* DamageEffectSpec, float DamageMagnitude, float OldValue, float NewValue)
{
	OnHealthChanged.Broadcast(this, OldValue, NewValue, DamageInstigator);
}

void ULHealthComponent::HandleMaxHealthChanged(AActor* DamageInstigator, AActor* DamageCauser, const FGameplayEffectSpec* DamageEffectSpec, float DamageMagnitude, float OldValue, float NewValue)
{
	OnMaxHealthChanged.Broadcast(this, OldValue, NewValue, DamageInstigator);
}