#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "PlugInComponent.generated.h"

class ACharacter;

DECLARE_LOG_CATEGORY_EXTERN(LogAshenPlugIn, Log, All);

/**
 * Base for all slottable character components.
 * Caches the owning Character on BeginPlay so subclasses can use it directly.
 */
UCLASS(Abstract, Blueprintable, ClassGroup=(Ashen), meta=(BlueprintSpawnableComponent))
class ASHENCASTLE_API UPlugInComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlugInComponent();

	/**
	 * Collects every component of type T on Owner, highest GetPriority() first.
	 * T must provide `int32 GetPriority() const`.
	 */
	template<typename T>
	static void GetPlugInsByPriority(const AActor* Owner, TArray<T*>& Out)
	{
		Out.Reset();
		if (!Owner)
		{
			return;
		}
		Owner->GetComponents<T>(Out);
		Out.StableSort([](const T& A, const T& B) { return A.GetPriority() > B.GetPriority(); });
	}

protected:
	virtual void BeginPlay() override;

	/** The Character this component is attached to. Null if the owner isn't a Character. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category="PlugIn")
	TObjectPtr<ACharacter> OwnerCharacter;
};
