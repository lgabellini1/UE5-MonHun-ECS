#pragma once
#include "CoreMinimal.h"

class FMonHunECSModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
