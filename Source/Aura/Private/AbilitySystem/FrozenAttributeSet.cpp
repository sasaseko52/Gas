// Copyright Mostafa Ibrahem


#include "AbilitySystem/FrozenAttributeSet.h"

#include "AbilitySystemBlueprintLibrary.h"
#include"AbilitySystemComponent.h"
#include "FrozenGameplayTags.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystem/FrozenAbilitySystemLibrary.h"
#include "GameFramework/Character.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Player/FrozenPlayerController.h"

UFrozenAttributeSet::UFrozenAttributeSet()
{
	const FFrozenGameplayTags& GameplayTags =FFrozenGameplayTags::Get();
	
	
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Primary_Strength,GetStrengthAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Primary_Intelligence,GetIntelligenceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Primary_Vigor,GetVigorAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Primary_Resilience,GetResilienceAttribute);
	
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_Armor,GetArmorAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_ArmorPenetration,GetArmorPenetrationAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_BlockChance,GetBlockChanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_CriticalHitChance,GetCriticalHitChanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_CriticalHitDamage,GetCriticalHitDamageAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_CriticalHitResistance,GetCriticalHitResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_HealthRegeneration,GetHealthRegenerationAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_ManaRegeneration,GetManaRegenerationAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_MaxMana,GetMaxManaAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Secondary_MaxHealth,GetMaxHealthAttribute);
	
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Fire,GetFireResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Ice,GetIceResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Poison,GetPoisonResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Death,GetDeathResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Terra,GetTerraResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Holy,GetHolyResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Physical,GetPhysicalResistanceAttribute);
	GameplayTagsToAttributes.Add(GameplayTags.Attributes_Resistance_Electric,GetElectricResistanceAttribute);
}

void UFrozenAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Health,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,MaxHealth,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Mana,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,MaxMana,COND_None,REPNOTIFY_Always);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Intelligence,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Strength,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Vigor,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Resilience,COND_None,REPNOTIFY_Always);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,Armor,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,ArmorPenetration,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,BlockChance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,CriticalHitChance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,CriticalHitDamage,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,CriticalHitResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,HealthRegeneration,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,ManaRegeneration,COND_None,REPNOTIFY_Always);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,FireResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,IceResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,DeathResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,TerraResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,HolyResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,PhysicalResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,PoisonResistance,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UFrozenAttributeSet,ElectricResistance,COND_None,REPNOTIFY_Always);
	
}




void UFrozenAttributeSet::SetEffectProperties(FEffectProperties& EffectProperties,
                                              const FGameplayEffectModCallbackData& Data)
{
	EffectProperties.EffectContextHandle = Data.EffectSpec.GetContext();
	
	EffectProperties.SourceAbilitySystemComponent = EffectProperties.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();
	
	if (IsValid(EffectProperties.SourceAbilitySystemComponent) && IsValid(EffectProperties.SourceAbilitySystemComponent->GetAvatarActor()) &&  EffectProperties.SourceAbilitySystemComponent->AbilityActorInfo.IsValid())
	{
		EffectProperties.SourceAvatarActor = EffectProperties.SourceAbilitySystemComponent->GetAvatarActor();
		EffectProperties.SourceController = EffectProperties.SourceAbilitySystemComponent->AbilityActorInfo->PlayerController.Get();
		if (EffectProperties.SourceController == nullptr && EffectProperties.SourceAvatarActor  != nullptr)
		{
			if (APawn* Pawn = Cast<APawn>(EffectProperties.SourceAvatarActor ))
			{
				EffectProperties.SourceController = Pawn->GetController();
			}
		}
		if (EffectProperties.SourceController)
		{
			EffectProperties.SourceCharacter = Cast<ACharacter>(EffectProperties.SourceController->GetPawn());
		}
	}
	
	if (Data.Target.GetAvatarActor() && Data.Target.AbilityActorInfo.IsValid())
	{
		EffectProperties.TargetAvatarActor = Data.Target.GetAvatarActor();
		EffectProperties.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		EffectProperties.TargetCharacter = Cast<ACharacter>(EffectProperties.TargetAvatarActor);
		EffectProperties.TargetAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(EffectProperties.TargetAvatarActor);
	}
}



void UFrozenAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	FEffectProperties EffectProps;
	SetEffectProperties(EffectProps,Data);
	
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(),0.f,GetMaxHealth()));
	}
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(),0.f,GetMaxMana()));
	}
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		const float CachedIncomingDamage = GetIncomingDamage();
		SetIncomingDamage(0.f);
		
		if (CachedIncomingDamage > 0.f )
		{
			const float NewHealth = GetHealth() - CachedIncomingDamage;
			SetHealth(FMath::Clamp(NewHealth,0.f,GetMaxHealth()));
			const bool bFatal = NewHealth <= 0.f;
			if (bFatal)
			{
				if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(EffectProps.TargetAvatarActor))
				{
					CombatInterface->Die();
				}
				  
			}
			else
			{
				FGameplayTagContainer TagContainer;
				TagContainer.AddTag(FFrozenGameplayTags::Get().Effects_HitReact);
				EffectProps.TargetAbilitySystemComponent->TryActivateAbilitiesByTag(TagContainer);
			}
			bool bBlockedHit = UFrozenAbilitySystemLibrary::IsBlockedHit(EffectProps.EffectContextHandle);
			bool bCriticalHit = UFrozenAbilitySystemLibrary::IsCriticalHit(EffectProps.EffectContextHandle);
			
			ShowFloatingText(EffectProps, CachedIncomingDamage,bBlockedHit,bCriticalHit);
		}
	}
}
void UFrozenAttributeSet::ShowFloatingText(const FEffectProperties& EffectProps, const float CachedIncomingDamage, bool bBlockedHit, bool bCriticalHit)
{
	if (EffectProps.SourceCharacter != EffectProps.TargetCharacter)
	{
		if (AFrozenPlayerController* FrozenPlayerController=	Cast<AFrozenPlayerController>(EffectProps.SourceCharacter->Controller))
		{
			FrozenPlayerController->ShowDamageText(CachedIncomingDamage, EffectProps.TargetCharacter,bBlockedHit,bCriticalHit);
			return;
		}
		if (AFrozenPlayerController* FrozenPlayerController=	Cast<AFrozenPlayerController>(EffectProps.TargetCharacter->Controller))
		{
			FrozenPlayerController->ShowDamageText(CachedIncomingDamage, EffectProps.TargetCharacter,bBlockedHit,bCriticalHit);
			
		}
	}
}


void UFrozenAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Health, OldHealth);
	
}

void UFrozenAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,MaxHealth, OldMaxHealth);
}

void UFrozenAttributeSet::OnRep_FireResistance(const FGameplayAttributeData& OldFireResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,FireResistance,OldFireResistance);
}

void UFrozenAttributeSet::OnRep_IceResistance(const FGameplayAttributeData& OldIceResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,IceResistance,OldIceResistance);
}
void UFrozenAttributeSet::OnRep_PoisonResistance(const FGameplayAttributeData& OldPoisonResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,PoisonResistance,OldPoisonResistance);
}
void UFrozenAttributeSet::OnRep_DeathResistance(const FGameplayAttributeData& OldDeathResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,DeathResistance,OldDeathResistance);
}

void UFrozenAttributeSet::OnRep_TerraResistance(const FGameplayAttributeData& OldTerraResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,TerraResistance,OldTerraResistance);
}

void UFrozenAttributeSet::OnRep_HolyResistance(const FGameplayAttributeData& OldHolyResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,HolyResistance,OldHolyResistance);
}
void UFrozenAttributeSet::OnRep_PhysicalResistance(const FGameplayAttributeData& OldPhysicalResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,PhysicalResistance,OldPhysicalResistance);
}
void UFrozenAttributeSet::OnRep_ElectricResistance(const FGameplayAttributeData& OldElectricResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,ElectricResistance,OldElectricResistance);
}
void UFrozenAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Mana, OldMana);
}

void UFrozenAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,MaxMana, OldMaxMana);
}
void UFrozenAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldStrength) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Strength, OldStrength)
}
void UFrozenAttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Intelligence, OldIntelligence)
}
void UFrozenAttributeSet::OnRep_Vigor(const FGameplayAttributeData& OldVigor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Vigor, OldVigor)
}
void UFrozenAttributeSet::OnRep_Resilience(const FGameplayAttributeData& OldResilience) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Resilience, OldResilience)
}

void UFrozenAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldArmor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,Armor, OldArmor)
}

void UFrozenAttributeSet::OnRep_ArmorPenetration(const FGameplayAttributeData& OldArmorPenetration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,ArmorPenetration, OldArmorPenetration)
}

void UFrozenAttributeSet::OnRep_BlockChance(const FGameplayAttributeData& OldBlockChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,BlockChance, OldBlockChance)
}

void UFrozenAttributeSet::OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,CriticalHitChance, OldCriticalHitChance)
}

void UFrozenAttributeSet::OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,CriticalHitDamage, OldCriticalHitDamage)
}

void UFrozenAttributeSet::OnRep_CriticalHitResistance(const FGameplayAttributeData& OldCriticalHitResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,CriticalHitResistance, OldCriticalHitResistance)
}

void UFrozenAttributeSet::OnRep_HealthRegeneration(const FGameplayAttributeData& OldHealthRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,HealthRegeneration, OldHealthRegeneration)
}

void UFrozenAttributeSet::OnRep_ManaRegeneration(const FGameplayAttributeData& OldManaRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UFrozenAttributeSet,ManaRegeneration, OldManaRegeneration)
}
