#pragma once
#include "ECSTypes.h"
#include "Misc/AutomationTest.h"
#include "Registry/ECSRegistry.h"
#include "System/ECSScheduler.h"
#include "System/ECSSystemRegistration.h"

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
	using FSystemRegistrationFunc = void (*)(ECS::FSystemRegistrar&);
public:
	explicit FTestContext(FSystemRegistrationFunc);
	~FTestContext();

	ECS::FRegistry  Registry;
	ECS::FScheduler Scheduler;
private:
	FDelegateHandle ProviderHandle;
};
