// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "GameFramework/Actor.h"
#include "Warrior_ProjectileBase.generated.h"

class UCapsuleComponent;
class UProjectileMovementComponent;
class UNiagaraComponent;

UENUM(BlueprintType)
enum class EProjectileDamagePolicy : uint8 
{
	InHit,
	OnBeginOverlap
};


UCLASS()
class WARRIOR_API AWarrior_ProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	AWarrior_ProjectileBase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadWrite, VisibleDefaultsOnly, Category = "Projectile")
	UCapsuleComponent* ProjectileCollisionSphere;
	
	UPROPERTY(BlueprintReadWrite, VisibleDefaultsOnly, Category = "Projectile")
	UNiagaraComponent* ProjectileNiagaraComponent;
	
	UPROPERTY(BlueprintReadWrite, VisibleDefaultsOnly, Category = "Projectile")
	UProjectileMovementComponent* ProjectileMovementComponent;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Projectile")
	EProjectileDamagePolicy ProjectileDamagePolicy = EProjectileDamagePolicy::InHit;

	UPROPERTY(BlueprintReadWrite, Category = "Projectile", meta = (ExposeOnSpawn = true))
	FGameplayEffectSpecHandle ProjectileDamageEffectSpecHandle;
	
	UFUNCTION()
	virtual void OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	virtual void OnProjectileBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Spawn Projectile Hit FX"))
	void BP_OnSpawnProjectileHitFX(const FVector& HitLocation);
	
	//Arrow
	UPROPERTY(EditDefaultsOnly, Category = "Projectile|Stick")
	bool bStickOnHit = false; 

	UPROPERTY(EditDefaultsOnly, Category = "Projectile|Stick")
	float StickLifeSpan = 8.f;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile|Stick")
	float StickDistance = 20.f;
	
private:
	void HandleApplyProjectileDamage(AActor* InHitPawn, const FGameplayEventData& InEventData);
	
	UPROPERTY()
	TArray<AActor*> OverlappedActors;
	
	void StickToTarget(const FHitResult& Hit);

	UFUNCTION()
	void OnStuckActorDestroyed(AActor* DestroyedActor);
};
