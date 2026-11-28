// Copyright Mostafa Ibrahem

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

class UBehaviorTreeComponent;
class UBlackboardComponent;
/**
 * 
 */
UCLASS()
class AURA_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
public:
	
	AEnemyAIController();
	
	
protected:
	
	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> BehaviorTreeComponent;
};
