#pragma once

#include "CoreMinimal.h"
#include "Character/Components/Look/LookPlugIn.h"
#include "FaceMovementLookPlugIn.generated.h"

/** Faces the direction of horizontal movement. Passes control on when (nearly) still. */
UCLASS(ClassGroup=(Ashen), meta=(BlueprintSpawnableComponent))
class ASHENCASTLE_API UFaceMovementLookPlugIn : public ULookPlugIn
{
	GENERATED_BODY()

public:
	UFaceMovementLookPlugIn();

protected:
	virtual bool ComputeDesiredYaw_Implementation(float& OutYaw) override;

	/** Below this horizontal speed the plug-in has no opinion. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Look", meta=(ClampMin="0.0", Units="cm/s"))
	float MinSpeed = 10.f;
};
