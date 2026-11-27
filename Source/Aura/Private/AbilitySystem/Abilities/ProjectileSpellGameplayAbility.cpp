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

void UProjectileSpellGameplayAbility::SpawnProjectile(const FVector& Location)
{
	
	
	if (!GetAvatarActorFromActorInfo()->HasAuthority()) return;
	
	ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	
	if (CombatInterface)
	{
		FVector SocketLocation = CombatInterface->GetCombatSocketLocation();
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SocketLocation);
		FRotator Rotation = (Location - SocketLocation).Rotation();
		UE_LOG(LogTemp, Warning,TEXT("SERVER Spawn Socket: %s | Target: %s"),*SocketLocation.ToString(),*Location.ToString());
		SpawnTransform.SetRotation(Rotation.Quaternion());
		
		AFrozenProjectile* Projectile = GetWorld()->SpawnActorDeferred<AFrozenProjectile>(ProjectileClass,SpawnTransform,GetOwningActorFromActorInfo(),
				GetOwningActorFromActorInfo()->GetInstigator(),ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		
		
		UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
		
		//*** { . . . CONTEXT HANDLE . . . }  ***
		FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
		ContextHandle.SetAbility(this);
		ContextHandle.AddSourceObject(Projectile);
		FHitResult HitResult;
		HitResult.Location = Location;
		ContextHandle.AddHitResult(HitResult);
		
		FGameplayEffectSpecHandle DamageSpecHandle = SourceASC->MakeOutgoingSpec(DamageEffect,GetAbilityLevel(),ContextHandle);
		
		
		FFrozenGameplayTags  GameplayTags = FFrozenGameplayTags::Get();
		
		for (auto& Pair : DamageTypes)
		{
			float ScaledDamage = Pair.Value.GetValueAtLevel(GetAbilityLevel());
			UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle,Pair.Key,ScaledDamage);
		}
		
		Projectile->DamageEffectSpecHandle = DamageSpecHandle;
		
		Projectile->FinishSpawning(SpawnTransform);
	}
	
	
	
	
}
