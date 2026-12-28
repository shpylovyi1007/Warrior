// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Warrior_AbilitySystemComponent.h"

#include "Warrior_GameplayTags.h"
#include "AbilitySystem/Abilities/Warrior_HeroGameplayAbility.h"

void UWarrior_AbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;
	
	ABILITYLIST_SCOPE_LOCK();

	for (FGameplayAbilitySpec& Spec : ActivatableAbilities.Items)
	{
		if (!Spec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;
	
		if (InInputTag.MatchesTag(WarriorGameplayTags::InputTag_Toggleable) && Spec.IsActive())
		{
			CancelAbilityHandle(Spec.Handle);
		}
		else
		{
			AbilitySpecInputPressed(Spec);
			TryActivateAbility(Spec.Handle);
		}
	}
}

void UWarrior_AbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;
	
	ABILITYLIST_SCOPE_LOCK();
	
	for (FGameplayAbilitySpec& Spec : ActivatableAbilities.Items)
	{
		if (!Spec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;
		
		AbilitySpecInputReleased(Spec);
		
		if (!Spec.IsActive()) continue;
		
		if (UGameplayAbility* Instance = Spec.GetPrimaryInstance())
		{
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, Spec.Handle,
				Instance->GetCurrentActivationInfo().GetActivationPredictionKey());
		}
		
		if (InInputTag.MatchesTag(WarriorGameplayTags::InputTag_MustBeHeld))
		{
			CancelAbilityHandle(Spec.Handle);
		}
	}
}

void UWarrior_AbilitySystemComponent::GrantHeroWeaponAbilities(const TArray<FWarriorHeroAbilitySet>& InDefaultWeaponAbilities, const TArray<FWarriorHeroSpecialAbilitySet>& InSpecialWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles)
{
	if (InDefaultWeaponAbilities.IsEmpty()) return;
	
	for (const FWarriorHeroAbilitySet& AbilitySet : InDefaultWeaponAbilities)
	{
		if (!AbilitySet.IsValid()) continue;
		
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);
		
		OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
	}
	
	for (const FWarriorHeroSpecialAbilitySet& SpecialAbilitySet : InSpecialWeaponAbilities)
	{
		if (!SpecialAbilitySet.IsValid()) continue;
		
		FGameplayAbilitySpec AbilitySpec(SpecialAbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(SpecialAbilitySet.InputTag);
		
		OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
	}
}

void UWarrior_AbilitySystemComponent::RemoveGrantedHeroWeaponAbilities(TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove)
{
	if (InSpecHandlesToRemove.IsEmpty()) return;
	
	for (const FGameplayAbilitySpecHandle& SpecHandle : InSpecHandlesToRemove)
	{
		if (SpecHandle.IsValid())
		{
			ClearAbility(SpecHandle);
		}
	}
	InSpecHandlesToRemove.Empty();
}

bool UWarrior_AbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTag)
{
	check(AbilityTag.IsValid());
	
	TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;
	GetActivatableGameplayAbilitySpecsByAllMatchingTags(AbilityTag.GetSingleTagContainer(), FoundAbilitySpecs);
	
	if (!FoundAbilitySpecs.IsEmpty())
	{
		const int32 RandomAbilityIndex = FMath::RandRange(0, FoundAbilitySpecs.Num() - 1);
		FGameplayAbilitySpec* FoundAbilitySpec = FoundAbilitySpecs[RandomAbilityIndex];
		check(FoundAbilitySpec);
		
		if (!FoundAbilitySpec->IsActive())
		{
			return TryActivateAbility(FoundAbilitySpec->Handle);
		}
	}
	
	return false;
}
