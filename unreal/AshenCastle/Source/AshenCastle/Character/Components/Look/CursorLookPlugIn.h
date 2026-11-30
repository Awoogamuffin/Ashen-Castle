#pragma once

#include "CoreMinimal.h"
#include "Character/Components/Look/LookPlugIn.h"
#include "CursorLookPlugIn.generated.h"

/** Faces the point under the mouse cursor (on a horizontal plane at the character's height). */
UCLASS(ClassGroup=(Ashen), meta=(BlueprintSpawnableComponent))
class ASHENCASTLE_API UCursorLookPlugIn : public ULookPlugIn
{
	GENERATED_BODY()

protected:
	virtual bool ComputeDesiredYaw_Implementation(float& OutYaw) override;
};
