// Copyright Mostafa Ibrahem

#pragma once

#include "CoreMinimal.h"
#include "Character/MainCharacterBase.h"
#include "Interaction/EnemyInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "EnemyCharacter.generated.h"


class UWidgetComponent;
class UBehaviorTree;
class AEnemyAIController;
UCLASS()
class AURA_API AEnemyCharacter : public AMainCharacterBase, public IEnemyInterface
{
	GENERATED_BODY()
	
public:
	AEnemyCharacter();
	
	virtual void PossessedBy(AController* NewController) override;
	//Enemy Interface
	virtual void HighlightActor()override;
	virtual void UnHighlightActor() override;
	virtual void SetCombatTarget_Implementation(AActor* Target) override;
	virtual AActor* GetCombatTarget_Implementation() override;
	UPROPERTY(BlueprintReadOnly)
	bool bHighlighted;
	
	//Combat Interface
	virtual int32 GetPlayerLevel() override;
	virtual void Die() override;
	
	
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnHealthChangedDelegate;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnMaxHealthChangedDelegate;
	
	void OnHitReactTagChanged(const FGameplayTag Tag, int32 TagCount);
	
	UPROPERTY(BlueprintReadOnly, Category= "Combat")
	bool bHitReact = false;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category= "Combat")
	float BaseSpeed = 250.f;
	
	UPROPERTY(BlueprintReadWrite, Category = "Combat")
	TObjectPtr<AActor> CombatTarget;
protected:
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo() override;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Class Defaults" , meta = (AllowPrivateAccess = true))
	int32 EnemyLevel = 1;
	
	
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;
	
	
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void OnMaxHealthChanged(const FOnAttributeChangeData& Data);
	
	
	//AI
	
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;
	
	UPROPERTY()
	TObjectPtr<AEnemyAIController> AIController;
	
private:
	
	
};
