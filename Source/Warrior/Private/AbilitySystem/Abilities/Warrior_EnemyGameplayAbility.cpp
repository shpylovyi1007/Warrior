// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Abilities/Warrior_EnemyGameplayAbility.h"

#include "Characters/Warrior_EnemyCharacter.h"

AWarrior_EnemyCharacter* UWarrior_EnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
	if (!CachedWarriorEnemyCharacter.IsValid())
	{
		CachedWarriorEnemyCharacter = Cast<AWarrior_EnemyCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedWarriorEnemyCharacter.IsValid() ? CachedWarriorEnemyCharacter.Get() : nullptr;
}

UEnemyCombatComponent* UWarrior_EnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{
	return GetEnemyCharacterFromActorInfo()->GetEnemyCombatComponent();
}
