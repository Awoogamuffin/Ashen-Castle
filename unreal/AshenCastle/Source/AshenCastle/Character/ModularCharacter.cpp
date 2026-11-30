#include "Character/ModularCharacter.h"

#include "Character/ModularCharacterMC.h"
#include "GameFramework/CharacterMovementComponent.h"

AModularCharacter::AModularCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UModularCharacterMC>(ACharacter::CharacterMovementComponentName))
{
	// Rotation is owned by the OrientationComponent, so nothing else should turn the character.
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = false;
}

void AModularCharacter::ApplyMovementInput(const FMovementIntent& Intent)
{
	MovementIntent = Intent;

	if (UMovementPlugIn* Movement = GetActiveMovementPlugIn())
	{
		Movement->ApplyMovementInput(Intent);
	}
	else if (!bWarnedNoMovementPlugIn)
	{
		bWarnedNoMovementPlugIn = true;
		UE_LOG(LogAshenPlugIn, Warning, TEXT("%s has no movement plug-in that wants control"), *GetName());
	}
}

UMovementPlugIn* AModularCharacter::GetActiveMovementPlugIn() const
{
	TArray<UMovementPlugIn*> Movements;
	UPlugInComponent::GetPlugInsByPriority(this, Movements);

	for (UMovementPlugIn* Movement : Movements)
	{
		if (Movement->WantsControl())
		{
			return Movement;
		}
	}
	return nullptr;
}

float AModularCharacter::ModifyMaxSpeed(float BaseSpeed) const
{
	const UMovementPlugIn* Movement = GetActiveMovementPlugIn();
	return Movement ? Movement->GetMaxSpeed(BaseSpeed) : BaseSpeed;
}
