// Copyright 2026 Alpercan Pinar. All Rights Reserved.
#pragma once

#include "Modules/ModuleManager.h"

class FVRAMBuddyModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
