#pragma once
#include "CoreMinimal.h"
#include "MonHunTypes.h"
#include "Engine/DataAsset.h"
#include "MonHunInteractableIconSet.generated.h"

UCLASS(Blueprintable)
class UMonHunInteractableIconSet : public UDataAsset
{
	GENERATED_BODY()

public:
	using KeyType = EInteractableType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<EInteractableType, TSoftObjectPtr<UTexture2D>> Icons;
};
