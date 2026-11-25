// Copyright Mostafa Ibrahem

#include "AbilitySystem/FrozenAbilitySystemGlobals.h"
#include "FrozenAbilityTypes.h"

FGameplayEffectContext* UFrozenAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	
	return new FFrozenGameplayEffectContext();
	
	
	
}
