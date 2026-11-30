#include "Character/Components/Look/FaceMovementLookPlugIn.h"

UFaceMovementLookPlugIn::UFaceMovementLookPlugIn()
{
	// Matches the old Blueprint setup: face movement while sprinting, beats CursorLook (priority 0).
	Priority = 10;
	Activation = ELookActivation::WhenSprinting;
}

bool UFaceMovementLookPlugIn::ComputeDesiredYaw_Implementation(float& OutYaw)
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return false;
	}

	const FVector Velocity = Owner->GetVelocity();
	if (Velocity.SizeSquared2D() < FMath::Square(MinSpeed))
	{
		return false;
	}

	OutYaw = FVector(Velocity.X, Velocity.Y, 0.f).Rotation().Yaw;
	return true;
}
