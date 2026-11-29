// Yevhenii Shpylovyi All Rights Reserved


#include "Components/Combat/HeroCombatComponent.h"

#include "Items/Weapons/Warrior_HeroWeapon.h"


AWarrior_HeroWeapon* UHeroCombatComponent::GetHeroCarriedWeaponByTag(FGameplayTag InWeaponTag)
{
	return Cast<AWarrior_HeroWeapon>(GetCharacterCarriedWeaponByTag(InWeaponTag));
}
