#pragma once

#include "CoreMinimal.h"
#include "Character/Components/PlugInComponent.h"
#include "OrientationComponent.generated.h"

class ULookPlugIn;

/**
 * Turns the character each frame. Asks the attached look plug-ins (highest Priority first) where to face,
 * and turns towards the first answer with an accelerating turn speed that eases out near the target.
 */
UCLASS(ClassGroup=(Ashen), meta=(BlueprintSpawnableComponent))
class ASHENCASTLE_API UOrientationComponent : public UPlugInComponent
{
	GENERATED_BODY()

public:
	UOrientationComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Turn the owner one step towards TargetYaw (world, degrees). */
	UFUNCTION(BlueprintCallable, Category="Orientation")
	void RotateTowardsYaw(float TargetYaw, float DeltaTime);

	/** The look plug-in that won this frame, or null. */
	UFUNCTION(BlueprintPure, Category="Orientation")
	ULookPlugIn* GetActiveLook() const { return ActiveLook; }

protected:
	/** Top turn speed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orientation|Turning",
		meta=(ClampMin="0.0", UIMax="1440.0", Units="deg/s"))
	float TurnSpeedMax = 720.f;

	/** How quickly turn speed builds up, in degrees per second per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orientation|Turning",
		meta=(ClampMin="0.0", UIMax="2880.0"))
	float TurnSpeedAcc = 720.f;

	/** Start easing out when the remaining angle could be covered in this many seconds at the current speed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orientation|Turning", AdvancedDisplay,
		meta=(ClampMin="0.0", UIMax="0.5", Units="s"))
	float SettleWindow = 0.1f;

	/** How much faster turn speed drops than it builds while easing out. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orientation|Turning", AdvancedDisplay,
		meta=(ClampMin="1.0", UIMax="20.0"))
	float SettleDecelMultiplier = 10.f;

	/** Interp speed of the final smooth approach. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orientation|Turning", AdvancedDisplay,
		meta=(ClampMin="0.0", UIMax="20.0"))
	float SettleInterpSpeed = 5.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="Orientation")
	float TurnSpeed = 0.f;

	UPROPERTY(VisibleInstanceOnly, Transient, Category="Orientation")
	TObjectPtr<ULookPlugIn> ActiveLook;
};
