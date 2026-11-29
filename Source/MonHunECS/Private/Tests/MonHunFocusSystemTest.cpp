#include "MonHunTestCommons.h"
#include "MonHunComponents.h"
#include "Systems/MonHunFocusSystem.h"
#include "Registry/ECSRegistry.h"
#include "UObjects/ECSNativeComponents.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_NoTarget,
	"MonHun::Focus::NoTarget", TestFlags);

bool FFocusTest_NoTarget::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);
	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	
	const ECS::FEntity GenericEntity = Test.Registry.Create();
	Test.Registry.Add<FECSTransform3D>(GenericEntity, FECSTransform3D({ 10.f, 10.f, 0.f }));

	Tick(Test.Registry, Test.Scheduler);
	TestEqual(TEXT("No target with no interactables"),
		FFocusSystem::TargetOf(Test.Registry, Hunter), ECS::FEntity::Null);
	
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_SingleTarget,
	"MonHun::Focus::SingleTargetInRange", TestFlags);

bool FFocusTest_SingleTarget::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);
	
	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity GatheringSpot = SpawnGatheringSpot(Test.Registry, { 10.f, 10.f, 0.f });

	Tick(Test.Registry, Test.Scheduler);
	TestEqual(TEXT("Single target in range"),
		FFocusSystem::TargetOf(Test.Registry, Hunter), GatheringSpot);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_OutOfRangeThreeDimensions,
	"MonHun::Focus::OutOfRangeThreeDimensions", TestFlags);

bool FFocusTest_OutOfRangeThreeDimensions::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);

	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity GatheringSpot = SpawnGatheringSpot(Test.Registry, { 80.f, 0.f, 80.f });

	Tick(Test.Registry, Test.Scheduler);
	TestEqual(TEXT("Single target out-of-range accounts for three-dimensional distance"),
		FFocusSystem::TargetOf(Test.Registry, Hunter), ECS::FEntity::Null);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_TargetChangesWithMovement,
	"MonHun::Focus::TargetChangesWithMovement", TestFlags);

bool FFocusTest_TargetChangesWithMovement::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);

	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity GatheringSpot = SpawnGatheringSpot(Test.Registry, { 10.f, 0.f, 10.f });

	Tick(Test.Registry, Test.Scheduler);
	TestEqual(TEXT("First, target is in range..."),
		FFocusSystem::TargetOf(Test.Registry, Hunter), GatheringSpot);

	MoveTo(Test.Registry, Hunter, { 200.f, 200.f, 0.f });

	Tick(Test.Registry, Test.Scheduler);
	TestEqual(TEXT("...then it goes out-of-range."),
		FFocusSystem::TargetOf(Test.Registry, Hunter), ECS::FEntity::Null);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_DepletedGatheringSpotIsNeverTarget,
	"MonHun::Focus::DepletedGatheringSpotIsNeverTarget", TestFlags);

bool FFocusTest_DepletedGatheringSpotIsNeverTarget::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);

	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity GatheringSpot = SpawnDepletedGatheringSpot(Test.Registry, { 10.f, 10.f, 0.f });

	Tick(Test.Registry, Test.Scheduler);
	TestEqual(TEXT("Depleted gathering spot is not a target"),
		FFocusSystem::TargetOf(Test.Registry, Hunter), ECS::FEntity::Null);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_MultipleTargetsNearest,
	"MonHun::Focus::MultipleTargetsNearest", TestFlags);

bool FFocusTest_MultipleTargetsNearest::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);

	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	
	const TArray<const FVector> Locations =
	{
		{10.f, 10.f, 0.f},
		{50.f, 0.f, 0.f},
		{1.f, 120.f, 10.f}
	};
	
	for (const int32 Permutations[6][3] = { {0,1,2}, {0,2,1}, {1,0,2}, {1,2,0}, {2,0,1}, {2,1,0} };
		 const auto& Order : Permutations)
	{
		TArray<const ECS::FEntity> GatheringSpots;

		for (const int32 Index : Order)
		{
			GatheringSpots.Add(
				SpawnGatheringSpot(Test.Registry, Locations[Index])
			);			
		}

		Tick(Test.Registry, Test.Scheduler);
		const ECS::FEntity Target = FFocusSystem::TargetOf(Test.Registry, Hunter);
		check(!Target.IsNull());
		check(Test.Registry.Get<FECSTransform3D>(Target));
		const FVector& Nearest = Test.Registry.Get<FECSTransform3D>(Target)->Location;
		
		TestEqual(TEXT("Multiple: nearest is targeted regardless of creation order"),
			Nearest, Locations[0]);
		
		for (auto Entity : GatheringSpots)
		{
			Test.Registry.Destroy(Entity);
		}
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_MultipleTargetsTiesAreDeterministic,
	"MonHun::Focus::MultipleTargetsTiesAreDeterministic", TestFlags);

bool FFocusTest_MultipleTargetsTiesAreDeterministic::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);

	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity Left   = SpawnGatheringSpot(Test.Registry, { -40.f, 0.f, 0.f });
	const ECS::FEntity Right  = SpawnGatheringSpot(Test.Registry, { 40.f, 0.f, 0.f });

	TArray<ECS::FEntity> Winners;

	for (int32 i = 0; i < 10; ++i)
	{
		Tick(Test.Registry, Test.Scheduler);
		Winners.Add(FFocusSystem::TargetOf(Test.Registry, Hunter));
	}

	bool bAlwaysSame = true;
	for (const ECS::FEntity& Winner : Winners)
	{
		if (Winner != Winners[0]) bAlwaysSame = false;
	}

	TestTrue(TEXT("Multiple targets ties are resolved deterministically"), bAlwaysSame);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFocusTest_EntityNeverAutoTargets,
	"MonHun::Focus::EntityNeverAutoTargets", TestFlags);

bool FFocusTest_EntityNeverAutoTargets::RunTest(const FString& Parameters)
{
	FTestContext Test(RegisterFocusSystem);
	
	const ECS::FEntity Hunter = SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity GatheringSpot = SpawnGatheringSpot(Test.Registry, { 500.f, 500.f, 0.f });
	
	Tick(Test.Registry, Test.Scheduler);

	checkf(FFocusSystem::TargetOf(Test.Registry, Hunter) != GatheringSpot,
		TEXT("GatheringSpot should be out-of-range for the test to work."));
	
	TestNotEqual(TEXT("Focus never auto-targets"),
		FFocusSystem::TargetOf(Test.Registry, Hunter), Hunter);

	return true;
}
