// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ModularCharacterMC.h"

#include "Character/ModularCharacter.h"

float UModularCharacterMC::GetMaxSpeed() const
{
    const float Base = Super::GetMaxSpeed();

    // Legacy path: the old Blueprint characters route through BP_ModularCharacterMC.
    if (GetClass()->IsFunctionImplementedInScript(TEXT("BP_GetMaxSpeed")))
    {
        return BP_GetMaxSpeed(Base);
    }

    if (const AModularCharacter* Character = Cast<AModularCharacter>(CharacterOwner))
    {
        return Character->ModifyMaxSpeed(Base);
    }
    return Base;
}
