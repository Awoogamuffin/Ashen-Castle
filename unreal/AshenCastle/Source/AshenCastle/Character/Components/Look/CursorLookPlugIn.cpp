#include "Character/Components/Look/CursorLookPlugIn.h"

#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"

bool UCursorLookPlugIn::ComputeDesiredYaw_Implementation(float& OutYaw)
{
	if (!OwnerCharacter)
	{
		return false;
	}

	APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController());
	if (!PC)
	{
		return false;
	}

	FVector RayOrigin, RayDir;
	if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDir) || FMath::IsNearlyZero(RayDir.Z))
	{
		return false;
	}

	// Intersect the cursor ray with a horizontal plane at the character's height.
	const FVector ActorLocation = OwnerCharacter->GetActorLocation();
	const double T = (ActorLocation.Z - RayOrigin.Z) / RayDir.Z;
	if (T <= 0.0)
	{
		return false;
	}

	const FVector ToCursor = (RayOrigin + RayDir * T) - ActorLocation;
	if (ToCursor.SizeSquared2D() < 1.0)
	{
		return false;
	}

	OutYaw = ToCursor.Rotation().Yaw;
	return true;
}
