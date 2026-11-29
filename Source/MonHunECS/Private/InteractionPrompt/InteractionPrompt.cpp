#include "InteractionPrompt.h"
#include "InteractionPromptWidget.h"
#include "MonHunUtils.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Settings/MonHunSettings.h"

constexpr float ReferenceDistance = 500.0f;

void UInteractionPromptSubsystem::PlayerControllerChanged(APlayerController* Controller)
{
	Super::PlayerControllerChanged(Controller);

	if (Widget)
	{
		Widget->RemoveFromParent();
		Widget = nullptr;
	}

	CurrentController = Controller;
	bShown = false;

	const auto* Settings = UMonHunSettings::GetChecked();
	checkf(Settings->InteractionPromptClass,
		TEXT("Set an interaction prompt blueprint class in settings."));

	Widget = CreateWidget<UInteractionPromptWidget>(
		Controller,
		Settings->InteractionPromptClass,
		FName(TEXT("Interaction_Prompt_Widget"))
	);

	Widget->SetVisibility(ESlateVisibility::Collapsed); 
	Widget->AddToViewport();
	Widget->SetAnchorsInViewport(FAnchors(0.f));
	
	const FVector2D BottomCenter(0.5f, 1.f);
	Widget->SetAlignmentInViewport(BottomCenter);
	Widget->SetRenderTransformPivot(BottomCenter);
}

void UInteractionPromptSubsystem::Tick(float DeltaTime)
{
	if (!bShown)			return;
	if (!CurrentController) return;

	FVector2D ScreenPos;
	if (bool bInViewport = UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
		CurrentController, WorldLocation, ScreenPos, false))
	{
		if (Widget->GetVisibility() == ESlateVisibility::Collapsed)
			Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
		Widget->SetPositionInViewport(ScreenPos, false);
		ScaleWidgetConstant();
	}
	else Widget->SetVisibility(ESlateVisibility::Collapsed);
	// Not calling Hide() because Widget is still technically in 'Shown' state,
	// just not on-screen at the moment.
}

void UInteractionPromptSubsystem::ScaleWidgetConstant() const
{
	if (const APlayerCameraManager* Camera = CurrentController->PlayerCameraManager)
	{
		const float Depth = FVector::DotProduct(
			WorldLocation - Camera->GetCameraLocation(),
			Camera->GetCameraRotation().Vector()
		);

		const float Scale = FMath::Clamp(
			ReferenceDistance / FMath::Max(Depth, 0.01f),
			0.2f, 1.f
		);

		Widget->SetRenderScale(FVector2D(Scale));
	}
}

bool UInteractionPromptSubsystem::IsTickable() const
{
	return bShown && Widget;
}

void UInteractionPromptSubsystem::OnRequest(FPendingRequest Pending)
{
	if (!Pending.IsSet())
	{
		Hide();
		return;
	}
	
	const FInteractionPromptRequest& Request = Pending.GetValue();
	WorldLocation = Request.WorldLocation;
	Show(ResolveIcons(Request));
}

void UInteractionPromptSubsystem::Show(const FInteractionPromptIcons& Icons)
{
	check(Widget);

	Widget->SetIcons(Icons);
	if (!bShown)
	{
		Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
		bShown = true;
	}
}

void UInteractionPromptSubsystem::Hide()
{
	check(Widget);
	
	if (bShown)
	{
		Widget->SetVisibility(ESlateVisibility::Collapsed);
		bShown = false;
	}
}

FInteractionPromptIcons UInteractionPromptSubsystem::ResolveIcons(
	const FInteractionPromptRequest& Request) const
{
	const auto* Settings = UMonHunSettings::GetChecked();
	FInteractionPromptIcons Icons;
	
	if (Request.Type == CachedIconResolution.LastInteractable) { Icons.Icon = CachedIconResolution.Resolved.Icon; }
	else
	{
		CachedIconResolution.LastInteractable = Request.Type;
		if (auto* InteractableIcons = Settings->ResolveIconSet<UMonHunInteractableIconSet>())
		{
			CachedIconResolution.Resolved.Icon = Icons.Icon = InteractableIcons->Find(Request.Type)->LoadSynchronous();
		}
	}
	
	if (CachedIconResolution.Controller == CurrentController) { Icons.InputKey = CachedIconResolution.Resolved.InputKey; }
	else
	{
		CachedIconResolution.Controller = CurrentController;

		const TArray<FKey> Keys = GetKeysForAction(
			CurrentController, Settings->InteractAction.LoadSynchronous()
		);
		
		if (auto* InputKeyIcons = Settings->ResolveIconSet<UMonHunInputKeyIconSet>();
			Keys.Num() > 0 && InputKeyIcons)
		{
			const FKey& PrimaryKey = Keys[0];
			if (const auto* FoundIcon = InputKeyIcons->Find(PrimaryKey))
				(CachedIconResolution.Resolved.InputKey = Icons.InputKey) = FoundIcon->LoadSynchronous();
		}
	}

	return Icons;
}

UInteractionPromptSubsystem* UInteractionPromptSubsystem::Get(const UWorld* World)
{
	check(GEngine);
	if (const ULocalPlayer* Player = World ? World->GetFirstLocalPlayerFromController() : nullptr)
	{
		return Player->GetSubsystem<UInteractionPromptSubsystem>();
	}
	return nullptr;
}
