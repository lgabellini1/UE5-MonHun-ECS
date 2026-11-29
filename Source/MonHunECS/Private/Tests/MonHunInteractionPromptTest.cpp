#include "MonHunTestCommons.h"
#include "MonHunComponents.h"
#include "Systems/MonHunFocusSystem.h"
#include "Systems/MonHunInteractionPromptSystem.h"
#include "Registry/ECSRegistry.h"
#include "System/ECSSystemRegistration.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInteractionPromptTest_OutputsRequests,
	"MonHun::InteractionPrompt::OutputsRequests", TestFlags);

bool FInteractionPromptTest_OutputsRequests::RunTest(const FString& Parameters)
{
	TOptional<FInteractionPromptRequest> Last;
	int32 Calls = 0;
	
	const FInteractionPromptSystem::FSink TestSink = [&](TOptional<FInteractionPromptRequest> Req)
    {
		if (Req.IsSet()){}
			Last.Emplace(Req.GetValue());
    	++Calls;
    };

	const auto RegisterSystems = [&TestSink](ECS::FSystemRegistrar& Registrar)
	{
		RegisterFocusSystem(Registrar);
		Registrar.Add<FInteractionPromptSystem>(TestSink);
	};
	
	FTestContext Test(RegisterSystems);

	const ECS::FEntity Hunter		= SpawnHunter(Test.Registry, FVector::ZeroVector);
	const ECS::FEntity Interactable = SpawnGatheringSpot(Test.Registry, { 10.f, 10.f, 0.f });

	Tick(Test.Registry, Test.Scheduler);
	check(FFocusSystem::TargetOf(Test.Registry, Hunter) == Interactable);
	TestEqual(TEXT("Sink is actually called"), Calls, 1);
	TestTrue(TEXT("A request is correctly put out under focus"), Last.IsSet());

	return true;
}
