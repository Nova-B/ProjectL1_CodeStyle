// Fill out your copyright notice in the Description page of Project Settings.


#include "LTaggedActor.h"

ALTaggedActor::ALTaggedActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ALTaggedActor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer = StaticGameplayTags;
}
