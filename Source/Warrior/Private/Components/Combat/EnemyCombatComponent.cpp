// Yevhenii Shpylovyi All Rights Reserved


#include "Components/Combat/EnemyCombatComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Warrior_FunctionLibrary.h"
#include "Warrior_GameplayTags.h"
#include "Characters/Warrior_EnemyCharacter.h"
#include "Components/CapsuleComponent.h"


void UEnemyCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	if (OverlappedActors.Contains(HitActor))
	{
		return;
	}
	OverlappedActors.AddUnique(HitActor);
	
	bool bIsValidBlock = false;
	
	const bool bIsPlayerBlocking = UWarrior_FunctionLibrary::NativeDoesActorHaveTag(HitActor, WarriorGameplayTags::Player_Status_Blocking);
	const bool bIsMyAttackUnblockable = UWarrior_FunctionLibrary::NativeDoesActorHaveTag(GetOwningPawn(), WarriorGameplayTags::Enemy_Status_Unblockable);
	
	if (bIsPlayerBlocking && !bIsMyAttackUnblockable)
	{
		bIsValidBlock = UWarrior_FunctionLibrary::IsValidBlock(GetOwningPawn(), HitActor);
	}
	
	FGameplayEventData EventData;
	EventData.Instigator = GetOwningPawn();
	EventData.Target = HitActor;
	
	if (bIsValidBlock)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			HitActor,
			WarriorGameplayTags::Player_Event_SuccessfulBlock,
			EventData
			);
	}
	else
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			GetOwningPawn(),
			WarriorGameplayTags::Shared_Event_MeleeHit,
			EventData
			);
	}
	
}

void UEnemyCombatComponent::ToggleBodyCollisionBox(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
	AWarrior_EnemyCharacter* OwningEnemyCharacter = GetOwningPawn<AWarrior_EnemyCharacter>();
	check(OwningEnemyCharacter);
	
	UCapsuleComponent* LeftHandCollisionComponent = OwningEnemyCharacter->GetEnemyLeftHandCollisionComponent();
	UCapsuleComponent* RightHandCollisionComponent = OwningEnemyCharacter->GetEnemyRightHandCollisionComponent();
	check(LeftHandCollisionComponent && RightHandCollisionComponent);
	
	switch (ToggleDamageType)
	{
	case EToggleDamageType::LeftHand:
		LeftHandCollisionComponent->SetCollisionEnabled(bShouldEnable ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
		break;
	case EToggleDamageType::RightHand:
		RightHandCollisionComponent->SetCollisionEnabled(bShouldEnable ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
		break;
	default:
		break;
	}
	
	if (!bShouldEnable)
	{
		OverlappedActors.Empty();
	}
}
