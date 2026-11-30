#include "Control/ModularPlayerController.h"

#include "Character/ModularCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

AModularPlayerController::AModularPlayerController()
{
	bShowMouseCursor = true;
}

void AModularPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!MappingContext)
	{
		UE_LOG(LogAshenPlugIn, Warning, TEXT("%s has no MappingContext assigned"), *GetName());
		return;
	}

	if (const ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->AddMappingContext(MappingContext, MappingPriority);
		}
	}
}

void AModularPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	if (!Input)
	{
		return;
	}

	if (MoveAction)
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AModularPlayerController::OnMove);
		Input->BindAction(MoveAction, ETriggerEvent::Completed, this, &AModularPlayerController::OnMove);
	}
	if (SprintAction)
	{
		Input->BindAction(SprintAction, ETriggerEvent::Started, this, &AModularPlayerController::OnSprintStarted);
		Input->BindAction(SprintAction, ETriggerEvent::Completed, this, &AModularPlayerController::OnSprintCompleted);
		Input->BindAction(SprintAction, ETriggerEvent::Canceled, this, &AModularPlayerController::OnSprintCompleted);
	}
}

void AModularPlayerController::OnMove(const FInputActionValue& Value)
{
	MoveInput = Value.Get<FVector2D>();
	PushIntent();
}

void AModularPlayerController::OnSprintStarted()
{
	bSprintHeld = true;
	PushIntent();
}

void AModularPlayerController::OnSprintCompleted()
{
	bSprintHeld = false;
	PushIntent();
}

void AModularPlayerController::PushIntent()
{
	if (AModularCharacter* Character = GetPawn<AModularCharacter>())
	{
		FMovementIntent Intent;
		Intent.Direction = MoveInput;
		Intent.bSprinting = bSprintHeld;
		Character->ApplyMovementInput(Intent);
	}
}
