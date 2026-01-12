// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTElectricFieldPhaseData.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTElectricFieldPhaseData)

FLTElectricFieldPhaseEntry ULTElectricFieldPhaseData::GetPhaseEntry(int32 Index) const
{
	if (IsValidPhaseIndex(Index))
	{
		return PhaseEntries[Index];
	}
	return FLTElectricFieldPhaseEntry();
}

bool ULTElectricFieldPhaseData::IsValidPhaseIndex(int32 Index) const
{
	return PhaseEntries.IsValidIndex(Index);
}

int32 ULTElectricFieldPhaseData::GetPhaseCount() const
{
	return PhaseEntries.Num();
}
