// Yevhenii Shpylovyi All Rights Reserved


#include "DataAssets/StartUpData/DataAsset_HeroStartUpData.h"

#include "AbilitySystem/Warrior_AbilitySystemComponent.h"
#include "AbilitySystem/Abilities/Warrior_GameplayAbility.h"

bool FWarriorHeroAbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}

void UDataAsset_HeroStartUpData::GiveToAbilitySystemComponent(UWarrior_AbilitySystemComponent* InWarriorASC, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InWarriorASC, ApplyLevel);
	
	for ( const auto& AbilitySet : HeroStartUpAbilitySets)
	{
		if (!AbilitySet.IsValid()) continue;
		 
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = InWarriorASC->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);
		
		InWarriorASC->GiveAbility(AbilitySpec);
	}
}
