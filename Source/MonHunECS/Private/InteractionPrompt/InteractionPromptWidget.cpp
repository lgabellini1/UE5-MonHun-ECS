#include "InteractionPromptWidget.h"
#include "Components/Image.h"

void UInteractionPromptWidget::SetIcons(const FInteractionPromptIcons& IconTextures)
{
	checkf(Icon && InputKeyIcon,
		TEXT("Icon images not set in the interaction prompt widget blueprint."))
	
	if (IconTextures.Icon &&
		IconTextures.Icon != CachedTextures.Icon)
	{
		Icon->SetBrushFromTexture(IconTextures.Icon, false);
		CachedTextures.Icon = IconTextures.Icon;
	}
	
	if (IconTextures.InputKey &&
		IconTextures.InputKey != CachedTextures.InputKey)
	{
		InputKeyIcon->SetBrushFromTexture(IconTextures.InputKey, false);
		CachedTextures.InputKey = IconTextures.InputKey;
	}
}
