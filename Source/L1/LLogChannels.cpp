// Fill out your copyright notice in the Description page of Project Settings.

#include "LLogChannels.h"

DEFINE_LOG_CATEGORY(LCustom); // Define the log category

#define UE_LOG_WITH_LOCATION(LogCategory, Verbosity, Format, ...) \
    UE_LOG(LogCategory, Verbosity, TEXT("[%s:%d] " Format), *FString(FPaths::GetCleanFilename(__FILE__)), __LINE__, ##__VA_ARGS__)
