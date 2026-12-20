// Copyright Mostafa Ibrahem


#include "AbilitySystem/Abilities/ProjectileSpellGameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "FrozenGameplayTags.h"
#include "Actor/FrozenProjectile.h"
#include "Interaction/CombatInterface.h"


void UProjectileSpellGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                      const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                      const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	
	
}

void UProjectileSpellGameplayAbility::SpawnProjectile(const FVector& TargetLocation, const FGameplayTag& SocketTag)
{
	
	
	if (!GetAvatarActorFromActorInfo()->HasAuthority()) return;
	
	FVector SocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(GetAvatarActorFromActorInfo(),SocketTag);
	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SocketLocation);
	FRotator Rotation = (TargetLocation - SocketLocation).Rotation();
	
	SpawnTransform.SetRotation(Rotation.Quaternion());
		
	AFrozenProjectile* Projectile = GetWorld()->SpawnActorDeferred<AFrozenProjectile>(ProjectileClass,SpawnTransform,GetOwningActorFromActorInfo(),
			GetOwningActorFromActorInfo()->GetInstigator(),ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		
		
	UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
		
	//*** { . . . CONTEXT HANDLE . . . }  ***
	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.SetAbility(this);
	ContextHandle.AddSourceObject(Projectile);
	FHitResult HitResult;
	HitResult.Location = TargetLocation;
	ContextHandle.AddHitResult(HitResult);
		
	FGameplayEffectSpecHandle DamageSpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass,GetAbilityLevel(),ContextHandle);
	
		
	for (auto& Pair : DamageTypes)
	{
		float ScaledDamage = Pair.Value.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle,Pair.Key,ScaledDamage);
	}
		
	Projectile->DamageEffectSpecHandle = DamageSpecHandle;
		
	Projectile->FinishSpawning(SpawnTransform);
	
}
