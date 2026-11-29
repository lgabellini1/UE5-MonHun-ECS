#pragma once
#include "InteractionPromptCommons.h"
#include "InteractionPrompt.generated.h"

class UInteractionPromptWidget;
class UInputAction;

UCLASS()
class UInteractionPromptSubsystem final : public ULocalPlayerSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
	
	using FPendingRequest = TOptional<FInteractionPromptRequest>;
public:
	virtual void PlayerControllerChanged(APlayerController*) override;
	
	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override;
	virtual ETickableTickType GetTickableTickType() const override { return ETickableTickType::Conditional; }

	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(
		UInteractionPromptSubsystem, STATGROUP_Tickables); }

	void OnRequest(FPendingRequest);

	static UInteractionPromptSubsystem* Get(const UWorld* World);
private:
	void Show(const FInteractionPromptIcons&);
	void Hide();

	void ScaleWidgetConstant() const;

	bool bShown = false;

	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY()
	APlayerController* CurrentController = nullptr;

	FInteractionPromptIcons ResolveIcons(const FInteractionPromptRequest&) const;

	struct FCachedIconState
	{
		FInteractionPromptIcons Resolved;
		EInteractableType		LastInteractable = EInteractableType::None;
		APlayerController*		Controller = nullptr;
	};
	mutable FCachedIconState CachedIconResolution;
	
	UPROPERTY()
	TObjectPtr<UInteractionPromptWidget> Widget;
};
