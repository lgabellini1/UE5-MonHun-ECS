#pragma once

UENUM(BlueprintType)
enum class EInteractableType : uint8
{
	GatheringSpot,
	None
};

UENUM(BlueprintType)
enum class EGatheringSpotType : uint8
{
	Carcass,
	Plant,
	None
};
