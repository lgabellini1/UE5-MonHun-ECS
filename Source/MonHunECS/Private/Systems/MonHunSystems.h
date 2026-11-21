#pragma once
#include "ECSTypes.h"

class FFocusSystem final : public ECS::ISystem
{
public:
	FFocusSystem() = default;
	explicit FFocusSystem(float InInteractionRadius)
		: InteractionRadius(InInteractionRadius)
	{}
	
	virtual void Update(ECS::FRegistry&, float DeltaTime) override;
	
	static ECS::FEntity TargetOf(ECS::FRegistry&, ECS::FEntity);
private:
	float InteractionRadius = 150.f;
};
