#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ModularPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * Turns player input into an FMovementIntent for an AModularCharacter.
 * Assign the input assets in a Blueprint subclass's Class Defaults.
 */
UCLASS(Blueprintable)
class ASHENCASTLE_API AModularPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AModularPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	int32 MappingPriority = 0;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> SprintAction;

private:
	void OnMove(const FInputActionValue& Value);
	void OnSprintStarted();
	void OnSprintCompleted();
	void PushIntent();

	FVector2D MoveInput = FVector2D::ZeroVector;
	bool bSprintHeld = false;
};
