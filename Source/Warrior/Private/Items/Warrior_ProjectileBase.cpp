// Yevhenii Shpylovyi All Rights Reserved


#include "Items/Warrior_ProjectileBase.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "NiagaraComponent.h"
#include "Warrior_FunctionLibrary.h"
#include "Warrior_GameplayTags.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/ProjectileMovementComponent.h"


AWarrior_ProjectileBase::AWarrior_ProjectileBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
	ProjectileCollisionSphere = CreateDefaultSubobject<UCapsuleComponent>("ProjectileCollisionBox");
	SetRootComponent(ProjectileCollisionSphere);
	ProjectileCollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ProjectileCollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	ProjectileCollisionSphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	ProjectileCollisionSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	ProjectileCollisionSphere->OnComponentHit.AddUniqueDynamic(this, &ThisClass::OnProjectileHit);
	ProjectileCollisionSphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::OnProjectileBeginOverlap);
	
	ProjectileNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("ProjectileNiagaraComponent");
	ProjectileNiagaraComponent->SetupAttachment(GetRootComponent());
	
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComponent");
	ProjectileMovementComponent->InitialSpeed = 700.f;
	ProjectileMovementComponent->MaxSpeed = 900.f;
	ProjectileMovementComponent->Velocity = FVector(1.f, 0, 0);
	ProjectileMovementComponent->ProjectileGravityScale = 1.f;

	InitialLifeSpan = 4.f;
}

void AWarrior_ProjectileBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (ProjectileDamagePolicy == EProjectileDamagePolicy::OnBeginOverlap)
	{
		ProjectileCollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	}
	
}

void AWarrior_ProjectileBase::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	BP_OnSpawnProjectileHitFX(Hit.ImpactPoint);
	
	APawn* HitPawn = Cast<APawn>(OtherActor);
	
	if (!HitPawn)
	{
		if (bStickOnHit) StickToTarget(Hit);
		else Destroy();
		return;
	}
	
	if (!UWarrior_FunctionLibrary::IsTargetPawnHostile(GetInstigator(), HitPawn))
	{
		Destroy();
		return;
	}
	
	FGameplayEventData Data;
	Data.Instigator = this;
	Data.Target = HitPawn;
	
	const bool bIsPlayerBlocking = UWarrior_FunctionLibrary::NativeDoesActorHaveTag(HitPawn, WarriorGameplayTags::Player_Status_Blocking);
	
	if (bIsPlayerBlocking && UWarrior_FunctionLibrary::IsValidBlock(this, HitPawn))
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			HitPawn, WarriorGameplayTags::Player_Event_SuccessfulBlock, Data);
		Destroy();
		return;
	}
	
	HandleApplyProjectileDamage(HitPawn, Data);
	
	if (bStickOnHit) StickToTarget(Hit);
	else Destroy();
	
}


void AWarrior_ProjectileBase::OnProjectileBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OverlappedActors.Contains(OtherActor)) return;
	
	OverlappedActors.AddUnique(OtherActor);
	
	if (APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		FGameplayEventData Data;
		Data.Instigator = GetInstigator();
		Data.Target = HitPawn;
		
		if (UWarrior_FunctionLibrary::IsTargetPawnHostile(GetInstigator(), HitPawn))
		{
			HandleApplyProjectileDamage(HitPawn, Data);
		}
	}
	
}

void AWarrior_ProjectileBase::HandleApplyProjectileDamage(AActor* InHitPawn, const FGameplayEventData& InEventData)
{
	check(ProjectileDamageEffectSpecHandle.IsValid());
	
	const bool bWasApplied = UWarrior_FunctionLibrary::ApplyGameplayEffectSpecHandleToTargetActor(GetInstigator(), InHitPawn, ProjectileDamageEffectSpecHandle);

	if (bWasApplied)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			InHitPawn,
			WarriorGameplayTags::Shared_Event_HitReact,
			InEventData
		);
	}

}

void AWarrior_ProjectileBase::StickToTarget(const FHitResult& Hit)
{
	ProjectileMovementComponent->StopMovementImmediately();
	ProjectileMovementComponent->Deactivate();
	ProjectileNiagaraComponent->Deactivate();
	SetActorEnableCollision(false);

	USceneComponent* AttachTarget = Hit.GetComponent();
	FVector StickLocation = Hit.ImpactPoint;
	FName BoneName = NAME_None;

	if (ACharacter* HitCharacter = Cast<ACharacter>(Hit.GetActor()))
	{
		USkeletalMeshComponent* Mesh = HitCharacter->GetMesh();
		AttachTarget = Mesh;

		FHitResult MeshHit;
		const FVector TraceEnd = Hit.ImpactPoint + GetActorForwardVector() * 150.f;

		if (Mesh->LineTraceComponent(MeshHit, Hit.ImpactPoint, TraceEnd, FCollisionQueryParams()))
		{
			StickLocation = MeshHit.ImpactPoint;
			BoneName = MeshHit.BoneName;
		}
		else
		{
			BoneName = Mesh->FindClosestBone(Hit.ImpactPoint);
			StickLocation = Mesh->GetBoneLocation(BoneName);
		}
	}

	SetActorLocation(StickLocation - GetActorForwardVector() * StickDistance);

	if (AttachTarget)
	{
		AttachToComponent(AttachTarget, FAttachmentTransformRules::KeepWorldTransform, BoneName);
	}

	if (AActor* HitActor = Hit.GetActor())
	{
		HitActor->OnDestroyed.AddUniqueDynamic(this, &ThisClass::OnStuckActorDestroyed);
	}

	SetLifeSpan(StickLifeSpan);
}

void AWarrior_ProjectileBase::OnStuckActorDestroyed(AActor* DestroyedActor)
{
	Destroy();
}


