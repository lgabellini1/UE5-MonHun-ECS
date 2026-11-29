#pragma once
#include "ECSTypes.h"
#include "Misc/AutomationTest.h"
#include "Registry/ECSRegistry.h"
#include "System/ECSScheduler.h"
#include "System/ECSSystemRegistration.h"
#include "Systems/MonHunFocusSystem.h"

namespace ECS { class FSystemRegistrar; }

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;
constexpr float DefaultDeltaTime = 0.016f;

ECS::FEntity SpawnHunter(ECS::FRegistry&, const FVector& Location);
ECS::FEntity SpawnGatheringSpot(ECS::FRegistry&, const FVector& Location);
ECS::FEntity SpawnDepletedGatheringSpot(ECS::FRegistry&, const FVector& Location);

void MoveTo(ECS::FRegistry&, ECS::FEntity, const FVector& NewLocation);

void Tick(ECS::FRegistry&, ECS::FScheduler&, float DeltaTime = DefaultDeltaTime);

/** Provides the necessary scaffolding for systems to run without a ECSSubsystem. */
class FTestContext
{
	using FSystemRegistrationFunc = TFunction<void(ECS::FSystemRegistrar&)>;
public:
	explicit FTestContext(FSystemRegistrationFunc,
		UWorld* InWorld = nullptr);
	~FTestContext();

	ECS::FRegistry  Registry;
	ECS::FScheduler Scheduler;
private:
	FDelegateHandle ProviderHandle;
};

// Systems

constexpr float TestInteractionRadius = 100.f;
static void RegisterFocusSystem(ECS::FSystemRegistrar& Registrar)
{
	Registrar.Add<FFocusSystem>(TestInteractionRadius);
}
