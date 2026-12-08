// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/Warrior_HeroGameplayAbility.h"
#include "Warrior_Hero_GA_TargetLock.generated.h"

class UWarrior_WidgetBase;
/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_Hero_GA_TargetLock : public UWarrior_HeroGameplayAbility
{
	GENERATED_BODY()
	
protected:
	//~ Begin UGameplayAbility Interface
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface
	
	
private:
	void TryLockOnTarget();
	void GetAvailableActorsToLock();
	AActor* GetNearestTargetFromAvailableActors(const TArray<AActor*>& InAvailableActors);
	void DrawTargetLockWidget();
	void CancelTargetLockAbility();
	void CleanUp();
	void SetTargetLockWidgetPosition();
	
	UPROPERTY(EditDefaultsOnly, Category = "Target Lock")
	float TraceBoxDistance = 5000.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Target Lock")
	FVector TraceBoxSize = FVector(3000.f, 3000.f, 300.f);
	
	UPROPERTY(EditDefaultsOnly, Category = "Target Lock")
	TArray<TEnumAsByte<EObjectTypeQuery>> BoxTraceChannel;
	
	UPROPERTY(EditDefaultsOnly, Category = "Target Lock")
	bool bShowPersistentDebugShape = false;
	
	UPROPERTY(EditDefaultsOnly, Category = "Target Lock")
	TSubclassOf<UWarrior_WidgetBase> TargetLockWidgetClass;
	
	UPROPERTY()
	UWarrior_WidgetBase* TargetLockWidget;
	
	UPROPERTY()
	TArray<AActor*> AvailableActorsToLock;
	
	UPROPERTY()
	AActor* TargetLockedActor;
	
	UPROPERTY()
	FVector2D TargetLockedWidgetSize = FVector2D::ZeroVector;
	
};
