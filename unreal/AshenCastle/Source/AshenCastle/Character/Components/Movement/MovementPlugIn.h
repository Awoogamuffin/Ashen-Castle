#pragma once

#include "CoreMinimal.h"
#include "Character/Components/PlugInComponent.h"
#include "MovementPlugIn.generated.h"

/** What the controller (player or AI) wants the character to do this frame. */
USTRUCT(BlueprintType)
struct ASHENCASTLE_API FMovementIntent
{
	GENERATED_BODY()

	/** X = right, Y = forward, relative to the controller's yaw. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	FVector2D Direction = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	bool bSprinting = false;
};

/**
 * Base for slottable movement behaviours.
 * The character uses the highest-Priority movement plug-in whose WantsControl() returns true.
 */
UCLASS(Abstract, Blueprintable, ClassGroup=(Ashen))
class ASHENCASTLE_API UMovementPlugIn : public UPlugInComponent
{
	GENERATED_BODY()

public:
	int32 GetPriority() const { return Priority; }

	/** Return false to let a lower-priority movement plug-in take over. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Movement")
	bool WantsControl() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Movement")
	void ApplyMovementInput(const FMovementIntent& Intent);

	/** Adjust the character movement component's max speed. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Movement")
	float GetMaxSpeed(float BaseSpeed) const;

protected:
	virtual bool WantsControl_Implementation() const { return true; }
	virtual void ApplyMovementInput_Implementation(const FMovementIntent& Intent) {}
	virtual float GetMaxSpeed_Implementation(float BaseSpeed) const { return BaseSpeed; }

	/** When several movement plug-ins want control, the highest priority wins. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="PlugIn|Selection")
	int32 Priority = 0;
};
