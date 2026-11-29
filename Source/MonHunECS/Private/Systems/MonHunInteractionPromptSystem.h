#pragma once
#include "ECSTypes.h"
#include "InteractionPrompt/InteractionPromptCommons.h"

class FInteractionPromptSystem final : public ECS::ISystem
{
public:
	using FSink = TFunction<void(
		TOptional<FInteractionPromptRequest>
	)>;
	
	explicit FInteractionPromptSystem(UWorld* InWorld);
	explicit FInteractionPromptSystem(const FSink& InSink);
	
	virtual void Update(ECS::FRegistry& Registry, float DeltaTime) override;
private:
	FSink Sink;
};
