// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Warrior_AbilitySystemComponent.h"

void UWarrior_AbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;
	
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;
		
		TryActivateAbility(AbilitySpec.Handle);
	}
}

void UWarrior_AbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
}
