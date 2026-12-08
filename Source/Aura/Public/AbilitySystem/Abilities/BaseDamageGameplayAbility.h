// Copyright Mostafa Ibrahem

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/BaseGameplayAbility.h"
#include "BaseDamageGameplayAbility.generated.h"

struct FTaggedMontage;
/**
 * 
 */
UCLASS()
class AURA_API UBaseDamageGameplayAbility : public UBaseGameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void CauseDamage(AActor* TargetActor);
	
	
	
	
	
	
protected:
		
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category= "Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category= "Damage")
	TMap<FGameplayTag,FScalableFloat> DamageTypes;
	
	UFUNCTION(Blueprintpure,Category= "Damage")
	FTaggedMontage GetRandomTaggedMontages(const TArray<FTaggedMontage>& TaggedMontages);
};
