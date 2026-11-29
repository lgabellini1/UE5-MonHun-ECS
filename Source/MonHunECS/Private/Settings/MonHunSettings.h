#pragma once
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "IconSets/MonHunInteractableIconSet.h"
#include "IconSets/MonHunInputKeyIconSet.h"
#include "MonHunSettings.generated.h"

class UInputAction;
class UMonHunInputKeyIconSet;
class UMonHunInteractableIconSet;
class UInteractionPromptWidget;

UCLASS(Config=Game, DefaultConfig)
class UMonHunSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	static const UMonHunSettings* GetChecked();

/* Interact */
	UPROPERTY(Category=Interact, EditAnywhere, meta=(ClampMin=0.0))
	float InteractionRadius = 150.f;
	
	UPROPERTY(Config, Category=Interact, EditAnywhere)
	TSoftObjectPtr<UInputAction> InteractAction;

	UPROPERTY(Config, Category=Interact, EditAnywhere)
	TSubclassOf<UInteractionPromptWidget> InteractionPromptClass;

/* Icons */
	template <typename TIconSet>
	using TIconMap = TMap<typename TIconSet::KeyType, TSoftObjectPtr<UTexture2D>>;
	
	template <typename TIconSet>
	const TIconMap<TIconSet>* ResolveIconSet() const;
private:
	UPROPERTY(Config, Category=Icons, EditAnywhere)
	TSoftObjectPtr<UMonHunInteractableIconSet> InteractableIcons;

	UPROPERTY(Config, Category=Icons, EditAnywhere)
	TSoftObjectPtr<UMonHunInputKeyIconSet> InputKeyIcons;
};

template <typename TIconSet>
const UMonHunSettings::TIconMap<TIconSet>* UMonHunSettings::ResolveIconSet() const
{
    const TIconSet* IconSet = nullptr;

    if constexpr (std::is_same_v<TIconSet, UMonHunInteractableIconSet>)
    {
        IconSet = InteractableIcons.LoadSynchronous();
    }
    else if constexpr (std::is_same_v<TIconSet, UMonHunInputKeyIconSet>)
    {
        IconSet = InputKeyIcons.LoadSynchronous();
    }
    else
    {
        static_assert(!std::is_same_v<TIconSet, TIconSet>, "ResolveIconSet: unsupported icon set type");
    }

    return IconSet ? &IconSet->Icons : nullptr;
}
