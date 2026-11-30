#include "Character/Components/Movement/StandardMovementPlugIn.h"

#include "GameFramework/Character.h"

void UStandardMovementPlugIn::ApplyMovementInput_Implementation(const FMovementIntent& Intent)
{
	bIsSprinting = Intent.bSprinting;

	if (!OwnerCharacter)
	{
		return;
	}

	const FRotator YawOnly(0.f, OwnerCharacter->GetControlRotation().Yaw, 0.f);
	const FRotationMatrix Basis(YawOnly);

	OwnerCharacter->AddMovementInput(Basis.GetUnitAxis(EAxis::Y), Intent.Direction.X, true);
	OwnerCharacter->AddMovementInput(Basis.GetUnitAxis(EAxis::X), Intent.Direction.Y, true);
}

float UStandardMovementPlugIn::GetMaxSpeed_Implementation(float BaseSpeed) const
{
	float ForwardBackward = 0.f;
	float LeftRight = 0.f;
	GetDirectionDots(ForwardBackward, LeftRight);

	const float Side = FMath::Abs(LeftRight) * StrafeModifier;

	const float FrontBack = ForwardBackward < 0.f
		? FMath::Abs(ForwardBackward) * BackModifier
		: ForwardBackward * (bIsSprinting ? SprintModifier : 1.f);

	return BaseSpeed * (FrontBack + Side);
}

void UStandardMovementPlugIn::GetDirectionDots(float& OutForwardBackward, float& OutLeftRight) const
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		OutForwardBackward = 1.f;
		OutLeftRight = 0.f;
		return;
	}

	const FVector Forward = Owner->GetActorForwardVector();
	const FVector Velocity2D(Owner->GetVelocity().X, Owner->GetVelocity().Y, 0.f);
	const FVector MoveDir = Velocity2D.IsNearlyZero(1e-4) ? Forward : Velocity2D.GetSafeNormal();

	OutForwardBackward = FVector::DotProduct(MoveDir, Forward);
	OutLeftRight = FVector::DotProduct(MoveDir, Owner->GetActorRightVector());
}
