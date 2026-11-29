#pragma once
#include "MonHunFocusSystem.h"
#include "MonHunInteractionPromptSystem.h"
#include "System/ECSSystemRegistration.h"

inline void RegisterSystems(ECS::FSystemRegistrar& Registrar)
{
	Registrar.Add<FFocusSystem>();
	Registrar.Add<FInteractionPromptSystem>();
}
