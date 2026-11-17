#pragma once
#include "CoreMinimal.h"

namespace ECS { class FSystemRegistrar; }

class FMonHunECSModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
private:
	static void RegisterSystems(ECS::FSystemRegistrar& Registrar);
};
