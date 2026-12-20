// Copyright Mostafa Ibrahem

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

// SINGLETON **Native Gameplay Tags


struct FFrozenGameplayTags
{
public:
	
	static const FFrozenGameplayTags& Get()
	{
		
		return GameplayTagsInstance;
	}
	
	static void InitializeNativeGameplayTags();
	
	
	
	
	
	FGameplayTag Attributes_Primary_Strength;
	FGameplayTag Attributes_Primary_Intelligence;
	FGameplayTag Attributes_Primary_Vigor;
	FGameplayTag Attributes_Primary_Resilience;
	
	
	FGameplayTag Attributes_Secondary_MaxHealth;
	FGameplayTag Attributes_Secondary_MaxMana;
	FGameplayTag Attributes_Secondary_Armor;
	FGameplayTag Attributes_Secondary_ArmorPenetration;
	FGameplayTag Attributes_Secondary_BlockChance;
	FGameplayTag Attributes_Secondary_CriticalHitChance;
	FGameplayTag Attributes_Secondary_CriticalHitDamage;
	FGameplayTag Attributes_Secondary_CriticalHitResistance;
	FGameplayTag Attributes_Secondary_HealthRegeneration;
	FGameplayTag Attributes_Secondary_ManaRegeneration;
	
	//Input Tag
	FGameplayTag InputTag_LMB;
	FGameplayTag InputTag_RMB;
	FGameplayTag InputTag_1;
	FGameplayTag InputTag_2;
	FGameplayTag InputTag_3;
	FGameplayTag InputTag_4;
	
	//Set by Caller
	
	FGameplayTag Damage;
	
	//Damage Types
		//Mage
	FGameplayTag Damage_Fire;
	FGameplayTag Damage_Death;
	FGameplayTag Damage_Electric;
	FGameplayTag Attributes_Resistance_Electric;
		//Druid
	FGameplayTag Damage_Poison;
	FGameplayTag Damage_Ice;
	FGameplayTag Damage_Terra;
		//Archer
	FGameplayTag Damage_Holy;
		//Knight
	FGameplayTag Damage_Physical;
	
		//Resistance
	FGameplayTag Attributes_Resistance_Fire;
	FGameplayTag Attributes_Resistance_Death;
	FGameplayTag Attributes_Resistance_Poison;
	FGameplayTag Attributes_Resistance_Ice;
	FGameplayTag Attributes_Resistance_Terra;
	FGameplayTag Attributes_Resistance_Holy;
	FGameplayTag Attributes_Resistance_Physical;
	
		//All Types
	TMap<FGameplayTag,FGameplayTag> DamageToResistance;
		//Abilities Tags
	FGameplayTag Abilities_Attack;
		// Attack Sockets
	FGameplayTag Socket_Weapon;
	FGameplayTag Socket_RightHand;
	FGameplayTag Socket_LeftHand;
	FGameplayTag Socket_Tail;
		//Montage Tags
	FGameplayTag Montage_Attack1;
	FGameplayTag Montage_Attack2;
	FGameplayTag Montage_Attack3;
	//Effects
	FGameplayTag Effects_HitReact;
	
	//Quests
	FGameplayTag QuestCollection_Goblin;
	FGameplayTag QuestCollection_Skeleton;
	FGameplayTag QuestCollection_Forest;
	FGameplayTag QuestCollection_Demon;
	
	
	FGameplayTag Quest_Goblin_GoblinExtermination;
	FGameplayTag Quest_Goblin_GoblinSecond;
	
	FGameplayTag Quest_Skeleton_SkeletonHunt;
	FGameplayTag Quest_Skeleton_DemonicSkeleton;
	
	FGameplayTag Quest_Demon_DemonCatch;
	FGameplayTag Quest_Demon_DemonMinionCatch;
	
	FGameplayTag Quest_Forest_Wolves;
	
protected:
	
	
	
private:
	
	static FFrozenGameplayTags GameplayTagsInstance;
};