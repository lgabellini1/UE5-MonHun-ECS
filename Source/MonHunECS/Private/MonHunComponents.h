#pragma once
#include "ECSTypes.h"
#include "MonHunTypes.h"
#include "MonHunComponents.generated.h"

USTRUCT(BlueprintType)
struct FECSInteractionFocus
{
	GENERATED_BODY()
	ECS::FEntity Target;
};

USTRUCT(BlueprintType)
struct FECSInteractable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EInteractableType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector PromptLocationOffset;
};
