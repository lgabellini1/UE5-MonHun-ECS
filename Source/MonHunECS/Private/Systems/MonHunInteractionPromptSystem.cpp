#include "MonHunInteractionPromptSystem.h"
#include "MonHunComponents.h"
#include "MonHunFocusSystem.h"
#include "ECSFunctions.h"
#include "InteractionPrompt/InteractionPrompt.h"
#include "UObjects/ECSNativeComponents.h"

static FInteractionPromptSystem::FSink MakeSink(UWorld* InWorld)
{
	return [WeakWorld = TWeakObjectPtr<UWorld>(InWorld)](TOptional<FInteractionPromptRequest> Request)
	{
		const UWorld* World = WeakWorld.Get();
		if (!World) return;

		if (UInteractionPromptSubsystem* Subsystem = UInteractionPromptSubsystem::Get(World))
		{
			Subsystem->OnRequest(Request);
		}
	};
}

FInteractionPromptSystem::FInteractionPromptSystem(UWorld* InWorld)
	: FInteractionPromptSystem(MakeSink(InWorld))
{}

FInteractionPromptSystem::FInteractionPromptSystem(const FSink& InSink)
	: Sink(InSink)
{}

void FInteractionPromptSystem::Update(ECS::FRegistry& Registry, float DeltaTime)
{
	ECS::ForEach<FECSInteractionFocus, FECSTransform3D>(Registry,
		[&](ECS::FEntity Hunter, const FECSInteractionFocus& Focus, const FECSTransform3D& PlayerTransform)
		{
			TOptional<FInteractionPromptRequest> Request;
			
			if (const ECS::FEntity FocusTarget = FFocusSystem::TargetOf(Registry, Hunter);
				!FocusTarget.IsNull())
			{
				const auto& [ Type, Offset ] = Registry.GetChecked<FECSInteractable>(FocusTarget);
				const auto& [ Location ] = Registry.GetChecked<FECSTransform3D>(FocusTarget);
				Request.Emplace(FInteractionPromptRequest(Type, Location + Offset));
			}
			
			Sink(Request);
		});
}
