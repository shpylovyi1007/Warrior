// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Warrior_ProjectileBase.generated.h"

class UProjectileMovementComponent;
class UNiagaraComponent;
class UBoxComponent;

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
	UBoxComponent* ProjectileCollisionBox;
	
	UPROPERTY(BlueprintReadWrite, VisibleDefaultsOnly, Category = "Projectile")
	UNiagaraComponent* ProjectileNiagaraComponent;
	
	UPROPERTY(BlueprintReadWrite, VisibleDefaultsOnly, Category = "Projectile")
	UProjectileMovementComponent* ProjectileMovementComponent;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Projectile")
	EProjectileDamagePolicy ProjectileDamagePolicy = EProjectileDamagePolicy::InHit;
};
