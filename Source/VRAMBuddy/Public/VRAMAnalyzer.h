// Copyright 2026 Alpercan Pinar. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VRAMAnalyzer.generated.h"

// Performs a set of heuristic optimizations on the currently selected texture assets in the Editor to reduce VRAM usage.

UCLASS()
class VRAMBUDDY_API UVRAMAnalyzer : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "VRAM Buddy")
		static void OptimizeSelectedTextures();

	UFUNCTION(BlueprintCallable,Category = "VRAM Buddy")
	    static void AnalyzeVRAMUsage();
	
};
