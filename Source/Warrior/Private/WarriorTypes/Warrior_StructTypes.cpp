// Yevhenii Shpylovyi All Rights Reserved


#include "WarriorTypes/Warrior_StructTypes.h"
#include "AbilitySystem/Abilities/Warrior_GameplayAbility.h"


bool FWarriorHeroAbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}

