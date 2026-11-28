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
	UFUNCTION(BlueprintPure, Category = "WarriorAbility")
	AWarrior_HeroCharacter* GetHeroCharacterFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "WarriorAbility")
	AWarrior_HeroController* GetHeroControllerFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "WarriorAbility")
	UHeroCombatComponent* GetHeroCombatComponentFromActorInfo();
	
private:
	TWeakObjectPtr<AWarrior_HeroCharacter> CachedWarriorHeroCharacter;
	TWeakObjectPtr<AWarrior_HeroController> CachedWarriorHeroController;
	TWeakObjectPtr<UHeroCombatComponent> CachedWarriorHeroCombatComponent;
};
