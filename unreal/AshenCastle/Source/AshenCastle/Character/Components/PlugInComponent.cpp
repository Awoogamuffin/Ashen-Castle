#include "Character/Components/PlugInComponent.h"

#include "GameFramework/Character.h"
#include "Engine/Engine.h"

DEFINE_LOG_CATEGORY(LogAshenPlugIn);

UPlugInComponent::UPlugInComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPlugInComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());

	if (!OwnerCharacter)
	{
		const FString Msg = FString::Printf(TEXT("Failed to cast target to character: %s"), *GetNameSafe(GetOwner()));
		UE_LOG(LogAshenPlugIn, Warning, TEXT("%s"), *Msg);

#if !UE_BUILD_SHIPPING
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan, Msg);
		}
#endif
	}
}
