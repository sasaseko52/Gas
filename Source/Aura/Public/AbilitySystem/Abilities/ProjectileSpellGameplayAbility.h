// Copyright Mostafa Ibrahem

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/BaseDamageGameplayAbility.h"
#include "ProjectileSpellGameplayAbility.generated.h"

class UGameplayEffect;
class AFrozenProjectile;
struct FGameplayTag;
UCLASS()
class AURA_API UProjectileSpellGameplayAbility : public UBaseDamageGameplayAbility
{
	GENERATED_BODY()
	
protected:
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TSubclassOf<AFrozenProjectile> ProjectileClass;
	
	UFUNCTION(BlueprintCallable, Category= "Projectile")
	void SpawnProjectile(const FVector& TargetLocation, const FGameplayTag& SocketTag);
	
	
	
};
