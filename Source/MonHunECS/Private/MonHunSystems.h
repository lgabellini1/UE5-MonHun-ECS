#pragma once
#include "ECSTypes.h"

class FFocusSystem final : public ECS::ISystem
{
public:
	virtual void Update(ECS::FRegistry& Registry, float DeltaTime) override;
private:
	float InteractionRadius = 150.f;
};
