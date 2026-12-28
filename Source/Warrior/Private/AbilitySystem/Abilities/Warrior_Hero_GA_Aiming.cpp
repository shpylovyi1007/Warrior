// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Abilities/Warrior_Hero_GA_Aiming.h"

#include "EnhancedInputSubsystems.h"
#include "Characters/Warrior_HeroCharacter.h"
#include "Controllers/Warrior_HeroController.h"
#include "GameFramework/CharacterMovementComponent.h"

void UWarrior_Hero_GA_Aiming::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	InitAimingMovement();
	InitAimingMappingContext();
	DrawAimingWidget();
	
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UWarrior_Hero_GA_Aiming::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	ResetAimingMovement();
	ResetAimingMappingContext();
	CleanUp();
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UWarrior_Hero_GA_Aiming::InitAimingMovement()
{
	CachedDefaultMaxWalkSpeed = GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed;
	GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = AimingMaxWalkSpeed;
}

void UWarrior_Hero_GA_Aiming::ResetAimingMovement()
{
	if (CachedDefaultMaxWalkSpeed > 0.f)
	{
		GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = CachedDefaultMaxWalkSpeed;
	}
}

void UWarrior_Hero_GA_Aiming::InitAimingMappingContext()
{
	const ULocalPlayer* HeroLocalPlayer = GetHeroControllerFromActorInfo()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(HeroLocalPlayer);

	check(Subsystem);
	
	Subsystem->AddMappingContext(AimingMappingContext, 3);
}

void UWarrior_Hero_GA_Aiming::ResetAimingMappingContext()
{
	if (!GetHeroControllerFromActorInfo()) return;
	
	const ULocalPlayer* HeroLocalPlayer = GetHeroControllerFromActorInfo()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(HeroLocalPlayer);

	check(Subsystem);
	Subsystem->RemoveMappingContext(AimingMappingContext);
}

void UWarrior_Hero_GA_Aiming::DrawAimingWidget()
{
	if (!AimingWidget)
	{
		check(AimingWidgetClass);
		
		AimingWidget = CreateWidget<UWarrior_WidgetBase>(GetHeroControllerFromActorInfo(), AimingWidgetClass);
		AimingWidget->AddToViewport();
	}
}

void UWarrior_Hero_GA_Aiming::SetAimingWidgetPosition()
{
	
}

void UWarrior_Hero_GA_Aiming::CleanUp()
{
	if (AimingWidget)
	{
		AimingWidget->RemoveFromParent();
	}
	AimingWidget = nullptr;
	CachedDefaultMaxWalkSpeed = 0.f;
}

void UWarrior_Hero_GA_Aiming::CancelAimingAbility()
{
	CancelAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true);
}
