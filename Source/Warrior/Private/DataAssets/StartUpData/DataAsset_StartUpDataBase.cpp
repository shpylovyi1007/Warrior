// Yevhenii Shpylovyi All Rights Reserved


#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "AbilitySystem/Abilities/Warrior_GameplayAbility.h"

#include "AbilitySystem/Warrior_AbilitySystemComponent.h"

void UDataAsset_StartUpDataBase::GiveToAbilitySystemComponent(UWarrior_AbilitySystemComponent* InWarriorASC, int32 ApplyLevel)
{
	check(InWarriorASC);
	
	GrantAbilities(ActivateOnGivenAbilities, InWarriorASC, ApplyLevel);
	GrantAbilities(ReactiveAbilities, InWarriorASC, ApplyLevel);
	
	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& GameplayEffect : StartUpGameplayEffects)
		{
			if (!GameplayEffect) continue;
			
			UGameplayEffect* EffectCDO = GameplayEffect->GetDefaultObject<UGameplayEffect>();
			InWarriorASC->ApplyGameplayEffectToSelf(EffectCDO, ApplyLevel, InWarriorASC->MakeEffectContext());
		}
	}
}

void UDataAsset_StartUpDataBase::GrantAbilities(const TArray<TSubclassOf<UWarrior_GameplayAbility>>& InAbilitiesToGive, UWarrior_AbilitySystemComponent* InWarriorASC, int32 ApplyLevel)
{
	if (InAbilitiesToGive.IsEmpty()) return;
	
	for (const auto& Ability : InAbilitiesToGive)
	{
		if (!Ability) continue;
		
		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InWarriorASC->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		
		InWarriorASC->GiveAbility(AbilitySpec);
	}
}
