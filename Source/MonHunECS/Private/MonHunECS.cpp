#include "MonHunECS.h"
#include "Systems/MonHunSystems.h"
#include "Modules/ModuleManager.h"
#include "System/ECSSystemRegistration.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FMonHunECSModule, MonHunECS, "MonHunECS");

FDelegateHandle ProviderHandle;

void FMonHunECSModule::StartupModule()
{
	ProviderHandle = ECS::RegisterSystemsProvider(
		ECS::FSystemsProvider::CreateStatic(&RegisterSystems)
	);
}

void FMonHunECSModule::ShutdownModule()
{
	ECS::UnregisterSystemsProvider(ProviderHandle);
}

void FMonHunECSModule::RegisterSystems(ECS::FSystemRegistrar& Registrar)
{
	Registrar.Add<FFocusSystem>();
}
