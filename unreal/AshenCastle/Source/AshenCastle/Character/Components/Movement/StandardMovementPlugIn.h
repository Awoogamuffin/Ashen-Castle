#pragma once

#include "CoreMinimal.h"
#include "Character/Components/Movement/MovementPlugIn.h"
#include "StandardMovementPlugIn.generated.h"

/**
 * Camera-relative movement. Speed depends on how the character is moving relative to where it faces:
 * full speed forwards (boosted when sprinting), scaled when strafing or moving backwards.
 */
UCLASS(ClassGroup=(Ashen), meta=(BlueprintSpawnableComponent))
class ASHENCASTLE_API UStandardMovementPlugIn : public UMovementPlugIn
{
	GENERATED_BODY()

protected:
	virtual void ApplyMovementInput_Implementation(const FMovementIntent& Intent) override;
	virtual float GetMaxSpeed_Implementation(float BaseSpeed) const override;

	/** Speed multiplier for sideways movement. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed",
		meta=(ClampMin="0.0", UIMin="0.0", UIMax="2.0"))
	float StrafeModifier = 0.7f;

	/** Speed multiplier for backwards movement. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed",
		meta=(ClampMin="0.0", UIMin="0.0", UIMax="2.0"))
	float BackModifier = 0.5f;

	/** Speed multiplier for forward movement while sprinting. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed",
		meta=(ClampMin="0.0", UIMin="0.0", UIMax="3.0"))
	float SprintModifier = 1.6f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="Movement")
	bool bIsSprinting = false;

private:
	/** Dot products of the (2D) movement direction against actor forward and right. Facing forward when still. */
	void GetDirectionDots(float& OutForwardBackward, float& OutLeftRight) const;
};
