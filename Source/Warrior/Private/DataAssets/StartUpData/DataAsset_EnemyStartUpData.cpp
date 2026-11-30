// Yevhenii Shpylovyi All Rights Reserved


#include "DataAssets/StartUpData/DataAsset_EnemyStartUpData.h"

#include "AbilitySystem/Warrior_AbilitySystemComponent.h"
#include "AbilitySystem/Abilities/Warrior_EnemyGameplayAbility.h"

void UDataAsset_EnemyStartUpData::GiveToAbilitySystemComponent(UWarrior_AbilitySystemComponent* InWarriorASC, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InWarriorASC, ApplyLevel);
	
	if (!EnemyCombatAbilities.IsEmpty())
	{
		for (const TSubclassOf<UWarrior_EnemyGameplayAbility>& AbilityClass : EnemyCombatAbilities)
		{
			if (!AbilityClass) continue;
			
			FGameplayAbilitySpec AbilitySpec(AbilityClass);
			AbilitySpec.SourceObject = InWarriorASC->GetAvatarActor();
			AbilitySpec.Level = ApplyLevel;
			
			InWarriorASC->GiveAbility(AbilitySpec);
		}
	}
}
