// Fill out your copyright notice in the Description page of Project Settings.


#include "LAbilityCost_ItemTagStack.h"

#include "Equipment/LGameplayAbility_FromEquipment.h"
#include "Inventory/LInventoryItemInstance.h"
#include "NativeGameplayTags.h"

//Tag 정의하는 매크로
UE_DEFINE_GAMEPLAY_TAG(TAG_ABILITY_FAIL_COST, "Ability.ActivateFail.Cost");


ULAbilityCost_ItemTagStack::ULAbilityCost_ItemTagStack()
{
	Quantity.SetValue(1);
	FailureTag = TAG_ABILITY_FAIL_COST;
}

bool ULAbilityCost_ItemTagStack::CheckCost(const ULGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (const ULGameplayAbility_FromEquipment* EquipmentAbility = Cast<const ULGameplayAbility_FromEquipment>(Ability))
	{
		if (ULInventoryItemInstance* ItemInstance = EquipmentAbility->GetAssociatedItem())
		{
			const int32 AbilityLevel = Ability->GetAbilityLevel(Handle, ActorInfo);

			const float NumStackReal = Quantity.GetValueAtLevel(AbilityLevel);
			const int NumStack = FMath::TruncToInt(NumStackReal);
			const bool bCanApplyCost = ItemInstance->GetStatTagStackCount(Tag) >= NumStack;

			if (!bCanApplyCost && OptionalRelevantTags && FailureTag.IsValid())
			{
				OptionalRelevantTags->AddTag(FailureTag);
			}

			return bCanApplyCost;
		}
	}

	return false;
}

void ULAbilityCost_ItemTagStack::ApplyCost(const ULGameplayAbility* Ability, const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	if (const ULGameplayAbility_FromEquipment* EquipmentAbility = Cast<const ULGameplayAbility_FromEquipment>(Ability))
	{
		if (ULInventoryItemInstance* ItemInstance = EquipmentAbility->GetAssociatedItem())
		{
			const int32 AbilityLevel = Ability->GetAbilityLevel(Handle, ActorInfo);

			const float NumStacksReal = Quantity.GetValueAtLevel(AbilityLevel);
			const int32 NumStacks = FMath::TruncToInt(NumStacksReal);

			ItemInstance->RemoveStatTagStack(Tag, NumStacks);
		}
	}
}
