#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MonHunInputKeyIconSet.generated.h"

UCLASS(Blueprintable)
class UMonHunInputKeyIconSet : public UDataAsset
{
	GENERATED_BODY()

public:
	using KeyType = FKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FKey, TSoftObjectPtr<UTexture2D>> Icons;
};
