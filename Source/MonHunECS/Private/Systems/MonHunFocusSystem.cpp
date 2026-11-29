#include "MonHunFocusSystem.h"
#include "MonHunComponents.h"
#include "MonHunTags.h"
#include "ECSFunctions.h"
#include "Settings/MonHunSettings.h"
#include "UObjects/ECSNativeComponents.h"

FFocusSystem::FFocusSystem()
	: FFocusSystem(UMonHunSettings::GetChecked()->InteractionRadius)
{}

FFocusSystem::FFocusSystem(float InInteractionRadius)
	: InteractionRadius(InInteractionRadius)
{
	check(InteractionRadius >= 0.f);
}

void FFocusSystem::Update(ECS::FRegistry& Registry, float DeltaTime)
{
	ECS::ForEach<FECSInteractionFocus, FECSTransform3D>(Registry,
		[&](ECS::FEntity Hunter, FECSInteractionFocus& Focus, const FECSTransform3D& PlayerTransform)
		{
			ECS::FEntity Closer;
			float CloserDistSq = FMath::Square(InteractionRadius);

			ECS::ForEach<FECSInteractable, FECSTransform3D>(Registry,
				ECS::TExcludeSet<FDepleted>(),
				[&](ECS::FEntity Entity, FECSInteractable&, const FECSTransform3D& Transform)
			{
				if (Entity == Hunter) return;
				
				if (const float DistSq = FVector::DistSquared(PlayerTransform.Location, Transform.Location);
					DistSq < CloserDistSq)
				{
					CloserDistSq = DistSq;
					Closer		 = Entity;
				}
			});

			Focus.Target = Closer;
		});
}

ECS::FEntity FFocusSystem::TargetOf(ECS::FRegistry& Registry, ECS::FEntity Entity)
{
	const auto* Focus = Registry.Get<FECSInteractionFocus>(Entity);
	return Focus ? Focus->Target : ECS::FEntity::Null;
}
