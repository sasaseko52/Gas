// Copyright Mostafa Ibrahem


#include "AbilitySystem/Abilities/BaseDamageGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

void UBaseDamageGameplayAbility::CauseDamage(AActor* TargetActor)
{
	FGameplayEffectSpecHandle DamageEffectSpecHandle= MakeOutgoingGameplayEffectSpec(DamageEffectClass,1);
	
	for (TTuple<FGameplayTag, FScalableFloat>& Pair : DamageTypes)
	{
		float ScaledDamage = Pair.Value.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageEffectSpecHandle,Pair.Key,ScaledDamage);
	}
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*DamageEffectSpecHandle.Data,
		UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor));
}
