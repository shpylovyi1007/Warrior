// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "Warrior_HeroGameplayAbility.h"
#include "Widgets/Warrior_WidgetBase.h"
#include "Warrior_Hero_GA_Aiming.generated.h"

/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_Hero_GA_Aiming : public UWarrior_HeroGameplayAbility
{
	GENERATED_BODY()
	
protected:
	//~ Begin UGameplayAbility Interface
	 virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	 virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface
	
 	
 private:
 	void InitAimingMovement();
 	void ResetAimingMovement();
 	void InitAimingMappingContext();
 	void ResetAimingMappingContext();
 	void DrawAimingWidget();
 	void CleanUp();
	
	UFUNCTION()
	void OnStartAimingEventReceived(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnAimingTick(float DeltaTime);
	
	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float AimingPitchMin = -45.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float AimingPitchMax = 45.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float AimingYawLimitLeft = 80.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float AimingYawLimitRight = 80.f;
 	
 	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
 	TSubclassOf<UWarrior_WidgetBase> AimingWidgetClass;
 	
 	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
 	UInputMappingContext* AimingMappingContext;
 	
 	UPROPERTY()
 	UWarrior_WidgetBase* AimingWidget;
 	
 	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
 	float AimingMaxWalkSpeed = 130.f;
	
 	UPROPERTY()
 	float CachedDefaultMaxWalkSpeed = 0.f;
 	
};
