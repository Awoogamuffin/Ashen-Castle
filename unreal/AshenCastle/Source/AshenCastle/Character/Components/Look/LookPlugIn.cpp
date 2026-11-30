#include "Character/Components/Look/LookPlugIn.h"

#include "Character/ModularCharacter.h"

bool ULookPlugIn::TryGetDesiredYaw(float& OutYaw)
{
	return IsActivationMet() && ComputeDesiredYaw(OutYaw);
}

bool ULookPlugIn::IsActivationMet() const
{
	if (Activation == ELookActivation::Always)
	{
		return true;
	}

	const AModularCharacter* Character = Cast<AModularCharacter>(GetOwner());
	const bool bSprinting = Character && Character->GetMovementIntent().bSprinting;

	return Activation == ELookActivation::WhenSprinting ? bSprinting : !bSprinting;
}
