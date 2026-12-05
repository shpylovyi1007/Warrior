// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Warrior_GameplayAbility.h"
#include "Warrior_EnemyGameplayAbility.generated.h"

class UEnemyCombatComponent;
class AWarrior_EnemyCharacter;
/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_EnemyGameplayAbility : public UWarrior_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	AWarrior_EnemyCharacter* GetEnemyCharacterFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	UEnemyCombatComponent* GetEnemyCombatComponentFromActorInfo();
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	FGameplayEffectSpecHandle MakeEnemyDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, const FScalableFloat& InDamageScalableFloat);
	
private:
	TWeakObjectPtr<AWarrior_EnemyCharacter> CachedWarriorEnemyCharacter;
	TWeakObjectPtr<UEnemyCombatComponent> CachedWarriorEnemyCombatComponent;
};
