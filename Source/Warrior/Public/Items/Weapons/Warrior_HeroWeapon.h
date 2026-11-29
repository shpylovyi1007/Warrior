// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "Warrior_WeaponBase.h"
#include "WarriorTypes/Warrior_StructTypes.h"
#include "Warrior_HeroWeapon.generated.h"


UCLASS()
class WARRIOR_API AWarrior_HeroWeapon : public AWarrior_WeaponBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WeaponsData")
	FWarriorHeroWeaponData HeroWeaponData;

	UFUNCTION(BlueprintCallable)
	void AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles) { GrantedAbilitySpecHandles = InSpecHandles; } 
	
	UFUNCTION(BlueprintPure)
	TArray<FGameplayAbilitySpecHandle> GetGrantedAbilitySpecHandles() const { return GrantedAbilitySpecHandles; }
	
private:
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitySpecHandles;
};
