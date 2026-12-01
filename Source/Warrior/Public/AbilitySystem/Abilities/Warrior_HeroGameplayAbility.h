// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/Warrior_GameplayAbility.h"
#include "Warrior_HeroGameplayAbility.generated.h"

class UHeroCombatComponent;
class AWarrior_HeroController;
class AWarrior_HeroCharacter;
/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_HeroGameplayAbility : public UWarrior_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	AWarrior_HeroCharacter* GetHeroCharacterFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	AWarrior_HeroController* GetHeroControllerFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	UHeroCombatComponent* GetHeroCombatComponentFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	FGameplayEffectSpecHandle MakeHeroDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag, int32 InUsedComboCount);
	
private:
	TWeakObjectPtr<AWarrior_HeroCharacter> CachedWarriorHeroCharacter;
	TWeakObjectPtr<AWarrior_HeroController> CachedWarriorHeroController;
	TWeakObjectPtr<UHeroCombatComponent> CachedWarriorHeroCombatComponent;
};
