#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/Components/Movement/MovementPlugIn.h"
#include "ModularCharacter.generated.h"

/**
 * Character whose behaviour comes from attached plug-in components:
 * movement plug-ins (input + speed), and look plug-ins driven by an OrientationComponent.
 * Controllers (player or AI) talk to it through ApplyMovementInput.
 */
UCLASS(Blueprintable)
class ASHENCASTLE_API AModularCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AModularCharacter(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category="Modular")
	void ApplyMovementInput(const FMovementIntent& Intent);

	UFUNCTION(BlueprintPure, Category="Modular")
	FMovementIntent GetMovementIntent() const { return MovementIntent; }

	/** Highest-priority movement plug-in that wants control, or null. */
	UFUNCTION(BlueprintPure, Category="Modular")
	UMovementPlugIn* GetActiveMovementPlugIn() const;

	/** Called by UModularCharacterMC to let the active movement plug-in adjust max speed. */
	float ModifyMaxSpeed(float BaseSpeed) const;

protected:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="Modular")
	FMovementIntent MovementIntent;

private:
	bool bWarnedNoMovementPlugIn = false;
};
