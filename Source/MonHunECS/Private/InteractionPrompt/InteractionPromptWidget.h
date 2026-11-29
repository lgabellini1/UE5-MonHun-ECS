#pragma once
#include "CoreMinimal.h"
#include "InteractionPromptCommons.h"
#include "Blueprint/UserWidget.h"
#include "InteractionPromptWidget.generated.h"

class UImage;

UCLASS(Blueprintable)
class UInteractionPromptWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetIcons(const FInteractionPromptIcons&);
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> Icon;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> InputKeyIcon;

	FInteractionPromptIcons CachedTextures;
};
