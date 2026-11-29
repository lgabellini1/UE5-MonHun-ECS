#pragma once
#include "MonHunTypes.h"
#include "InteractionPromptCommons.generated.h"

struct FInteractionPromptRequest
{
	EInteractableType Type;
	FVector			  WorldLocation;
};

USTRUCT()
struct FInteractionPromptIcons
{
	GENERATED_BODY()
	
	UPROPERTY()
	UTexture2D* Icon	 = nullptr;
	
	UPROPERTY()
	UTexture2D* InputKey = nullptr;
	
	bool operator==(const FInteractionPromptIcons& Other) const
	{
		return Icon == Other.Icon
			&& InputKey == Other.InputKey;
	}
};
