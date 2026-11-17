#include "MonHunSystems.h"
#include "MonHunComponents.h"
#include "MonHunTags.h"
#include "ECSFunctions.h"

void FFocusSystem::Update(ECS::FRegistry& Registry, float DeltaTime)
{
	ECS::ForEach<FInteractionFocus, FTransform3D>(Registry,
		[&](ECS::FEntity Player, FInteractionFocus& Focus, FTransform3D& PlayerTransform)
		{
			ECS::FEntity Closer;
			float CloserDistSq = FMath::Square(InteractionRadius);

			ECS::ForEach<FInteractable, FTransform3D>(Registry,
				ECS::TExcludeSet<FDepletedGatheringSpot>(),
				[&](ECS::FEntity Entity, FInteractable&, FTransform3D& Transform)
			{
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
