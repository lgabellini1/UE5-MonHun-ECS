#pragma once
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"

inline TArray<FKey> GetKeysForAction(const APlayerController* Controller, const UInputAction* Action)
{
	if (!Controller || !Action) return {};

	TArray<FKey> Keys;
	
	if (const ULocalPlayer* LocalPlayer = Controller->GetLocalPlayer())
	{
		if (const UEnhancedInputLocalPlayerSubsystem* Subsystem =
				LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			for (const FKey& Key : Subsystem->QueryKeysMappedToAction(Action))
			{
				Keys.Add(Key);
			}
		}
	}
	return Keys;
}
