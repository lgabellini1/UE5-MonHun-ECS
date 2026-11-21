#include "MonHunTestCommons.h"
#include "MonHunComponents.h"
#include "MonHunTags.h"
#include "Registry/ECSRegistry.h"
#include "System/ECSSystemRegistration.h"

ECS::FEntity SpawnHunter(ECS::FRegistry& Registry, const FVector& Location)
{
	const ECS::FEntity Hunter = Registry.Create();
	Registry.Add<FTransform3D>(Hunter, { Location });
	Registry.Add<FInteractionFocus>(Hunter);
	return Hunter;
}

ECS::FEntity SpawnGatheringSpot(ECS::FRegistry& Registry, const FVector& Location)
{
	const ECS::FEntity GatheringSpot = Registry.Create();
	Registry.Add<FTransform3D>(GatheringSpot, { Location });
	Registry.Add<FInteractable>(GatheringSpot);
	return GatheringSpot;
}

ECS::FEntity SpawnDepletedGatheringSpot(ECS::FRegistry& Registry, const FVector& Location)
{
	const ECS::FEntity GatheringSpot = SpawnGatheringSpot(Registry, Location);
	Registry.Add<FDepleted>(GatheringSpot);
	return GatheringSpot;
}

void MoveTo(ECS::FRegistry& Registry, ECS::FEntity Entity, const FVector& NewLocation)
{
	if (FTransform3D* Transform = Registry.Get<FTransform3D>(Entity))
	{
		Transform->Location = NewLocation;
	}
}

void Tick(ECS::FRegistry& Registry, ECS::FScheduler& Scheduler, float DeltaTime)
{
	Scheduler.Update(Registry, DeltaTime);
}

FTestContext::FTestContext(FSystemRegistrationFunc SystemsProvider)
	: ProviderHandle(ECS::RegisterSystemsProvider(
		ECS::FSystemsProvider::CreateStatic(SystemsProvider)
	))
{
	auto Sink = [this](TUniquePtr<ECS::ISystem> System) -> ECS::ISystem&
	{
		return Scheduler.Add(MoveTemp(System));
	};

	ECS::FSystemRegistrar Registrar(Sink);

	ECS::ForEachProvider([&](const ECS::FSystemsProvider& Provider)
	{
		Provider.ExecuteIfBound(Registrar);
	});
}

FTestContext::~FTestContext()
{
	ECS::UnregisterSystemsProvider(ProviderHandle);
}
