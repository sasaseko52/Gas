// Copyright Mostafa Ibrahem


#include "AbilitySystem/FrozenAbilitySystemLibrary.h"

#include "FrozenAbilityTypes.h"
#include "AbilitySystem/FrozenAttributeSet.h"
#include "Game/FrozenGameMode.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Player/FrozenPlayerState.h"
#include "UI/HUD/FrozenHUD.h"
#include "UI/WidgetController/FrozenWidgetController.h"

UOverlayWidgetController* UFrozenAbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject,0))
	{
		if (AFrozenHUD* FrozenHUD = Cast<AFrozenHUD>(PC->GetHUD()))
		{
			AFrozenPlayerState* PS = PC->GetPlayerState<AFrozenPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			
			const FWidgetControllerParameters WidgetControllerParameters(PC,PS,ASC,AS);
			
			return FrozenHUD->GetOverlayWidgetController(WidgetControllerParameters);
			
		}
	}
	return nullptr;
}

UAttributeMenuWidgetController* UFrozenAbilitySystemLibrary::GetAttributeMenuWidgetController(const UObject* WorldContextObject)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject,0))
	{
		if (AFrozenHUD* FrozenHUD = Cast<AFrozenHUD>(PC->GetHUD()))
		{
			AFrozenPlayerState* PS = PC->GetPlayerState<AFrozenPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			
			const FWidgetControllerParameters WidgetControllerParameters(PC,PS,ASC,AS);
			
			return FrozenHUD->GetAttributeMenuWidgetController(WidgetControllerParameters);
			
		}
		
	}
	return nullptr;
}

UQuestLogWidgetController* UFrozenAbilitySystemLibrary::GetQuestLogWidgetController(const UObject* WorldContextObject)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject,0))
	{
		if (AFrozenHUD* FrozenHUD = Cast<AFrozenHUD>(PC->GetHUD()))
		{
			AFrozenPlayerState* PS = PC->GetPlayerState<AFrozenPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			
			const FWidgetControllerParameters WidgetControllerParameters(PC,PS,ASC,AS);
			
			return FrozenHUD->GetQuestLogWidgetController(WidgetControllerParameters);
			
		}
		
	}
	
	
	return nullptr;
}

void UFrozenAbilitySystemLibrary::InitializeDefaultAttributes(UAbilitySystemComponent* ASC, const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level)
{
	
	UCharacterClassInfo* CharacterClassInfo =GetCharacterClassInfo(WorldContextObject);
	AActor* AvatarActor = ASC->GetAvatarActor();
	
	FCharacterClassDefaultInfo CharacterClassDefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	
	FGameplayEffectContextHandle PrimaryContextHandle = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle PrimarySpecHandle=	ASC->MakeOutgoingSpec(CharacterClassDefaultInfo.PrimaryAttributes,Level,PrimaryContextHandle);
	PrimaryContextHandle.AddSourceObject(AvatarActor);
	ASC->ApplyGameplayEffectSpecToSelf(*PrimarySpecHandle.Data.Get());
	
	
	FGameplayEffectContextHandle SecondaryContextHandle = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle SecondarySpecHandle=	ASC->MakeOutgoingSpec( CharacterClassInfo->SecondaryAttributes,Level,SecondaryContextHandle);
	SecondaryContextHandle.AddSourceObject(AvatarActor);
	ASC->ApplyGameplayEffectSpecToSelf(*SecondarySpecHandle.Data.Get());
	
	FGameplayEffectContextHandle VitalContextHandle = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle VitalSpecHandle=	ASC->MakeOutgoingSpec( CharacterClassInfo->VitalAttributes,Level,VitalContextHandle);
	VitalContextHandle.AddSourceObject(AvatarActor);
	ASC->ApplyGameplayEffectSpecToSelf(*VitalSpecHandle.Data.Get());
	
}

void UFrozenAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC,ECharacterClass CharacterClass)
{
	UCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject);
	if (!CharacterClassInfo) return;
	for (TSubclassOf<UGameplayAbility> Ability :CharacterClassInfo->CommonGameplayAbilities)
	{
		
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
		ASC->GiveAbility(AbilitySpec);
	}
	
	const FCharacterClassDefaultInfo& DefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	for (TSubclassOf<UGameplayAbility> Ability : DefaultInfo.StartUpAbilities)
	{
		ICombatInterface* CombatInterface = Cast<ICombatInterface>(ASC->GetAvatarActor());
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability,CombatInterface->GetPlayerLevel());
		ASC->GiveAbility(AbilitySpec);
	}
	
}

UCharacterClassInfo* UFrozenAbilitySystemLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
	AFrozenGameMode* FrozenGameMode = Cast<AFrozenGameMode>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!FrozenGameMode) return nullptr;
	
	return FrozenGameMode->CharacterInfoClass;
	
}

bool UFrozenAbilitySystemLibrary::IsBlockedHit(const FGameplayEffectContextHandle& Handle)
{
	
	if (const FFrozenGameplayEffectContext* FrozenContext = static_cast<const FFrozenGameplayEffectContext*>(Handle.Get()))
	{
		return	FrozenContext->IsBlockedHit();
	}
	return false;
}

bool UFrozenAbilitySystemLibrary::IsCriticalHit(const FGameplayEffectContextHandle& Handle)
{
	if (const FFrozenGameplayEffectContext* FrozenContext = static_cast<const FFrozenGameplayEffectContext*>(Handle.Get()))
	{
		return	FrozenContext->IsCriticalHit();
	}
	return false;
}

void UFrozenAbilitySystemLibrary::SetIsBlockedHit( FGameplayEffectContextHandle& Handle, bool bInIsBlocked)
{
	if ( FFrozenGameplayEffectContext* FrozenContext = static_cast< FFrozenGameplayEffectContext*>(Handle.Get()))
	{
		FrozenContext->SetIsBlockedHit(bInIsBlocked);
	}
}

void UFrozenAbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& Handle, bool bInIsCriticalHit)
{
	if ( FFrozenGameplayEffectContext* FrozenContext = static_cast< FFrozenGameplayEffectContext*>(Handle.Get()))
	{
		FrozenContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}

void UFrozenAbilitySystemLibrary::GetLivePlayersWithRadius(const UObject* WorldContextObject, TArray<AActor*>& OverlappingActors, const TArray<AActor*>& IgnoredActors, float Radius, const FVector& SphereOrigin)
{
	FCollisionQueryParams SphereParams;
	SphereParams.AddIgnoredActors(IgnoredActors);
	
	TArray<FOverlapResult> OverlapResults;
	if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject,EGetWorldErrorMode::LogAndReturnNull))
	{
		World->OverlapMultiByObjectType(OverlapResults,SphereOrigin,FQuat::Identity, 
			FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects),FCollisionShape::MakeSphere(Radius),SphereParams);
		for (FOverlapResult& Overlap : OverlapResults)
		{
			if ( Overlap.GetActor()->Implements<UCombatInterface>() && !ICombatInterface::Execute_IsDead(Overlap.GetActor()))
			{
				OverlappingActors.AddUnique(Overlap.GetActor());
			}
		}
	}
	
}

bool UFrozenAbilitySystemLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{	
	const bool BothArePlayers =	FirstActor->ActorHasTag(FName("Player")) && SecondActor->ActorHasTag(FName("Player"));
	const bool BothAreEnemies = FirstActor->ActorHasTag(FName("Enemy")) && SecondActor->ActorHasTag(FName("Enemy"));;
	const bool BothAreFriends = BothArePlayers || BothAreEnemies;
	
	return !BothAreFriends;
}
