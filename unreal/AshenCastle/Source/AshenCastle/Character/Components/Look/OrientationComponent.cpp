#include "Character/Components/Look/OrientationComponent.h"

#include "Character/Components/Look/LookPlugIn.h"

UOrientationComponent::UOrientationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UOrientationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TArray<ULookPlugIn*> Looks;
	GetPlugInsByPriority(GetOwner(), Looks);

	ActiveLook = nullptr;
	for (ULookPlugIn* Look : Looks)
	{
		float Yaw = 0.f;
		if (Look->TryGetDesiredYaw(Yaw))
		{
			ActiveLook = Look;
			RotateTowardsYaw(Yaw, DeltaTime);
			break;
		}
	}
}

void UOrientationComponent::RotateTowardsYaw(float TargetYaw, float DeltaTime)
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	const FRotator Current = Owner->GetActorRotation();
	const FRotator Target(0.f, TargetYaw, 0.f);
	const float Remaining = FMath::Abs((Target - Current).GetNormalized().Yaw);

	FRotator NewRotation;
	if (Remaining < TurnSpeed * SettleWindow)
	{
		// Close: bleed off turn speed and ease in smoothly.
		TurnSpeed = FMath::FInterpConstantTo(TurnSpeed, 0.f, DeltaTime, TurnSpeedAcc * SettleDecelMultiplier);
		NewRotation = FMath::RInterpTo(Current, Target, DeltaTime, SettleInterpSpeed);
	}
	else
	{
		// Far: build up turn speed and turn at a constant rate.
		TurnSpeed = FMath::FInterpConstantTo(TurnSpeed, TurnSpeedMax, DeltaTime, TurnSpeedAcc);
		NewRotation = FMath::RInterpConstantTo(Current, Target, DeltaTime, TurnSpeed);
	}

	Owner->SetActorRotation(NewRotation);
}
