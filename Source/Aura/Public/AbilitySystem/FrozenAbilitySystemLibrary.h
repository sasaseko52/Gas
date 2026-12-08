// Copyright Mostafa Ibrahem

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Data/CharacterClassInfo.h"
#include "FrozenAbilitySystemLibrary.generated.h"


class UAttributeMenuWidgetController;
class UAbilitySystemComponent;
class UQuestLogWidgetController;
class UOverlayWidgetController;
/**
 * 
 */
UCLASS()
class AURA_API UFrozenAbilitySystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	
public:
	
	UFUNCTION(BlueprintPure, Category = "FrozenAbilitySystemLibrary|Widget Controller")
	static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);
	
	
	UFUNCTION(BlueprintPure, Category = "FrozenAbilitySystemLibrary|Widget Controller")
	static UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);

	UFUNCTION(BlueprintPure, Category = "FrozenAbilitySystemLibrary|Widget Controller")
	static UQuestLogWidgetController* GetQuestLogWidgetController(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable, Category = "FrozenAbilitySystemLibrary|Character Class Info")
	static void InitializeDefaultAttributes(UAbilitySystemComponent* ASC,const UObject* WorldContextObject,ECharacterClass CharacterClass,  float  Level);
	
	UFUNCTION(BlueprintCallable, Category = "FrozenAbilitySystemLibrary|Character Class Info")
	static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ECharacterClass CharacterClass);
	
	UFUNCTION(BlueprintCallable, Category = "FrozenAbilitySystemLibrary|Character Class Info")
	static UCharacterClassInfo* GetCharacterClassInfo(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "FrozenAbilitySystemLibrary|Gameplay Context")
	static bool IsBlockedHit(const FGameplayEffectContextHandle& Handle);

	UFUNCTION(BlueprintPure, Category = "FrozenAbilitySystemLibrary|Gameplay Context")
	static bool IsCriticalHit(const FGameplayEffectContextHandle& Handle);
	
	UFUNCTION(BlueprintCallable, Category = "FrozenAbilitySystemLibrary|Gameplay Context")
	static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& Handle, bool bInIsBlocked);
	
	UFUNCTION(BlueprintCallable, Category = "FrozenAbilitySystemLibrary|Gameplay Context")
	static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& Handle, bool bInIsCriticalHit);
	
	UFUNCTION(BlueprintCallable, Category = "FrozenAbilitySystemLibrary|Gameplay Context")
	static void GetLivePlayersWithRadius(const UObject* WorldContextObject, TArray<AActor*>& OverlappingActors,const TArray<AActor*>& IgnoredActors, float Radius, const FVector& SphereOrigin);
	
	UFUNCTION(BlueprintPure, Category = "FrozenAbilitySystemLibrary|Gameplay Context")
	static bool IsNotFriend(AActor* FirstActor, AActor* SecondActor);
};
