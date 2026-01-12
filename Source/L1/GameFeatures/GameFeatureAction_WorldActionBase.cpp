
#include "GameFeatureAction_WorldActionBase.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"

void UGameFeatureAction_WorldActionBase::OnGameFeatureActivating(FGameFeatureActivatingContext& Context)
{
	// Add to any worlds with associated game instances that have already been initialized
	for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
	{
		//GameFeature는 Engine Subsystem으로 PIE 환경에서 여러 개의 GameInstance가 있는 경우 필요한 GameInstance에 적절하게 적용되어야 한다.
		//그렇기 때문에 WorldContext가 필요하다.
		if (Context.ShouldApplyToWorldContext(WorldContext))
		{
			AddToWorld(WorldContext, Context);
		}
	}
}

