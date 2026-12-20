// Copyright Mostafa Ibrahem


#include "FrozenGameplayTags.h"
#include "GameplayTagsManager.h"

FFrozenGameplayTags FFrozenGameplayTags::GameplayTagsInstance;

void FFrozenGameplayTags::InitializeNativeGameplayTags()
{
	
	//Primary 
GameplayTagsInstance.Attributes_Primary_Strength = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Strength"),FString("Strength"));
GameplayTagsInstance.Attributes_Primary_Vigor =	UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Vigor"),FString("Vigor"));
GameplayTagsInstance.Attributes_Primary_Intelligence =UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Intelligence"),FString("Intelligence"));
GameplayTagsInstance.Attributes_Primary_Resilience=	UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Resilience"),FString("Resilience"));
	//Secondary
GameplayTagsInstance.Attributes_Secondary_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.MaxHealth"),FString("MaxHealth"));
GameplayTagsInstance.Attributes_Secondary_MaxMana = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.MaxMana"),FString("MaxMana"));
GameplayTagsInstance.Attributes_Secondary_Armor = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.Armor"),FString("Armor"));
GameplayTagsInstance.Attributes_Secondary_ArmorPenetration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.ArmorPenetration"),FString("ArmorPenetration"));
GameplayTagsInstance.Attributes_Secondary_BlockChance = 	UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.BlockChance"),FString("BlockChance"));
GameplayTagsInstance.Attributes_Secondary_CriticalHitChance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitChance"),FString("CriticalHitChance"));
GameplayTagsInstance.Attributes_Secondary_CriticalHitDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitDamage"),FString("CriticalHitDamage"));
GameplayTagsInstance.Attributes_Secondary_CriticalHitResistance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitResistance"),FString("CriticalHitResistance"));
GameplayTagsInstance.Attributes_Secondary_HealthRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.HealthRegeneration"),FString("HealthRegeneration"));
GameplayTagsInstance.Attributes_Secondary_ManaRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.ManaRegeneration"),FString("ManaRegeneration"));
	
	//InputTags
	
	GameplayTagsInstance.InputTag_LMB = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.LMB"),FString("LMB"));	
	GameplayTagsInstance.InputTag_RMB = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.RMB"),FString("RMB"));
	GameplayTagsInstance.InputTag_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.1"),FString("1"));
	GameplayTagsInstance.InputTag_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.2"),FString("2"));
	GameplayTagsInstance.InputTag_3 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.3"),FString("3"));
	GameplayTagsInstance.InputTag_4 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.4"),FString("4"));
	
	//Set by Caller 
	
	GameplayTagsInstance.Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage"),FString("Damage"));
	
	//Damage Types
	GameplayTagsInstance.Damage_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Fire"),FString("Fire"));
	GameplayTagsInstance.Damage_Ice = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Ice"),FString("Ice"));
	GameplayTagsInstance.Damage_Death = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Death"),FString("Death"));
	GameplayTagsInstance.Damage_Poison = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Poison"),FString("Poison"));
	GameplayTagsInstance.Damage_Terra = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Terra"),FString("Terra"));
	GameplayTagsInstance.Damage_Holy = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Holy"),FString("Holy"));
	GameplayTagsInstance.Damage_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Physical"),FString("Physical"));
	GameplayTagsInstance.Damage_Electric = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Electric"),FString("Electric"));
	//Resistance 
	GameplayTagsInstance.Attributes_Resistance_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Fire"),FString("Resistance Fire"));
	GameplayTagsInstance.Attributes_Resistance_Ice = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Ice"),FString("Resistance Ice"));
	GameplayTagsInstance.Attributes_Resistance_Death = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Death"),FString("Resistance Death"));
	GameplayTagsInstance.Attributes_Resistance_Poison = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Poison"),FString("Resistance Poison"));
	GameplayTagsInstance.Attributes_Resistance_Terra = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Terra"),FString("Resistance Terra"));
	GameplayTagsInstance.Attributes_Resistance_Holy = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Holy"),FString("Resistance Holy"));
	GameplayTagsInstance.Attributes_Resistance_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Physical"),FString("Resistance Physical"));
	GameplayTagsInstance.Attributes_Resistance_Electric= UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Resistance.Electric"),FString("Resistance Electric"));
	//Damage To Resistance MAP
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Fire, GameplayTagsInstance.Attributes_Resistance_Fire);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Ice,GameplayTagsInstance.Attributes_Resistance_Ice);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Death, GameplayTagsInstance.Attributes_Resistance_Death);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Poison,GameplayTagsInstance.Attributes_Resistance_Poison);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Terra, GameplayTagsInstance.Attributes_Resistance_Terra);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Holy,GameplayTagsInstance.Attributes_Resistance_Holy);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Physical, GameplayTagsInstance.Attributes_Resistance_Physical);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.Damage_Electric, GameplayTagsInstance.Attributes_Resistance_Electric);
	//Abilities Tags
	GameplayTagsInstance.Abilities_Attack= UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Attack"),FString("Attack Abilities"));
	
	//Effects
	GameplayTagsInstance.Effects_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Effects.HitReact"),FString("HitReact"));
	// Sockets
	GameplayTagsInstance.Socket_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Socket.Weapon"),FString("Weapon "));
	GameplayTagsInstance.Socket_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Socket.RightHand"),FString("RightHand "));
	GameplayTagsInstance.Socket_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Socket.LeftHand"),FString("LeftHand "));
	GameplayTagsInstance.Socket_Tail = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Socket.Tail"),FString("Tail "));
	//Montages
	GameplayTagsInstance.Montage_Attack1 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.1"),FString("Montage attack 1"));
	GameplayTagsInstance.Montage_Attack2 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.2"),FString("Montage attack 2"));
	GameplayTagsInstance.Montage_Attack3 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.3"),FString("Montage attack 3"));
	//Quest Collection Tags 
GameplayTagsInstance.QuestCollection_Goblin = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("QuestCollection.Goblin"),FString("Goblin Quest Collection"));
GameplayTagsInstance.QuestCollection_Skeleton = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("QuestCollection.Skeleton"),FString("Skeleton Quest Collection"));
GameplayTagsInstance.QuestCollection_Demon = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("QuestCollection.Demon"),FString("Demon Quest Collection"));
GameplayTagsInstance.QuestCollection_Forest = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("QuestCollection.Forest"),FString("Forest Quest Collection"));
	
	//Quest Tags
GameplayTagsInstance.Quest_Goblin_GoblinExtermination = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Goblin.GoblinExtermination"),FString("GoblinExtermination"));
GameplayTagsInstance.Quest_Goblin_GoblinSecond = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Goblin.GoblinSecond"),FString("GoblinSecond"));
	
GameplayTagsInstance.Quest_Skeleton_SkeletonHunt = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Skeleton.Hunt"),FString("Hunt"));
GameplayTagsInstance.Quest_Skeleton_DemonicSkeleton = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Skeleton.DemonicSkeleton"),FString("Hunt"));
	
	
GameplayTagsInstance.Quest_Forest_Wolves =  UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Forest.Wolves"),FString("Wolves Hunt"));
	
GameplayTagsInstance.Quest_Demon_DemonCatch = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Demon.DemonCatch"),FString("DemonCatch"));
	
GameplayTagsInstance.Quest_Demon_DemonMinionCatch = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Quest.Demon.DemonMinionCatch"),FString("DemonMinionCatch"));	
	
}

