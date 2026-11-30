#pragma once

#include "CoreMinimal.h"
#include "Character/Components/PlugInComponent.h"
#include "LookPlugIn.generated.h"

UENUM(BlueprintType)
enum class ELookActivation : uint8
{
	Always,
	WhenSprinting,
	WhenNotSprinting,
};

/**
 * Base for slottable "where should I face?" behaviours.
 * Look plug-ins never rotate the character themselves: the OrientationComponent asks each one,
 * highest Priority first, and turns towards the first answer it gets.
 */
UCLASS(Abstract, Blueprintable, ClassGroup=(Ashen))
class ASHENCASTLE_API ULookPlugIn : public UPlugInComponent
{
	GENERATED_BODY()

public:
	int32 GetPriority() const { return Priority; }

	/** Checks Activation, then asks the plug-in for a yaw. False means "pass to the next plug-in". */
	bool TryGetDesiredYaw(float& OutYaw);

protected:
	/** Override this: return true and fill OutYaw (world space, degrees) to take control this frame. */
	UFUNCTION(BlueprintNativeEvent, Category="Look")
	bool ComputeDesiredYaw(float& OutYaw);
	virtual bool ComputeDesiredYaw_Implementation(float& OutYaw) { return false; }

	bool IsActivationMet() const;

	/** When several look plug-ins have an answer, the highest priority wins. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="PlugIn|Selection")
	int32 Priority = 0;

	/** Extra condition before this plug-in is even asked. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="PlugIn|Selection")
	ELookActivation Activation = ELookActivation::Always;
};
