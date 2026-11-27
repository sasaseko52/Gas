// Copyright Mostafa Ibrahem


#include "Character/PlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/FrozenAbilitySystemComponent.h"
#include "AbilitySystem/QuestManagerComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/FrozenPlayerController.h"
#include "Player/FrozenPlayerState.h"
#include "UI/HUD/FrozenHUD.h"

APlayerCharacter::APlayerCharacter()
{
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f,400.f,0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}


void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	InitAbilityActorInfo();
	
	AddCharacterAbilities();
}

void APlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActorInfo(); 
}

int32 APlayerCharacter::GetPlayerLevel()
{
	const AFrozenPlayerState* FrozenPlayerState = GetPlayerState<AFrozenPlayerState>();
	check(FrozenPlayerState);
	return FrozenPlayerState->GetPlayerLevel();
}

void APlayerCharacter::InitAbilityActorInfo()
{
	AFrozenPlayerState* FrozenPlayerState = GetPlayerState<AFrozenPlayerState>();
	check(FrozenPlayerState);
	FrozenPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(FrozenPlayerState,this);
	Cast<UFrozenAbilitySystemComponent>(FrozenPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	AbilitySystemComponent = FrozenPlayerState->GetAbilitySystemComponent();
	AttributeSet = FrozenPlayerState->GetAttributeSet();
	FrozenPlayerState->GetQuestManagerComponent()->InitializeQuestStates();
	
	if (AFrozenPlayerController* FrozenPlayerController = Cast<AFrozenPlayerController>(GetController()))
	{
		if (AFrozenHUD* FrozenHUD= Cast<AFrozenHUD>(FrozenPlayerController->GetHUD()))
		{
			FrozenHUD->InitOverlay(FrozenPlayerController,FrozenPlayerState,AbilitySystemComponent,AttributeSet);
		}
	}
	if (HasAuthority())
	{
		InitializeDefaultAttributes();
	}
	
	
}
