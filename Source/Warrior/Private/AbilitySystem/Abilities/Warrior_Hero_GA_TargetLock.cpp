// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Abilities/Warrior_Hero_GA_TargetLock.h"

#include "EnhancedInputSubsystems.h"
#include "WarriorDebugHelper.h"
#include "Warrior_FunctionLibrary.h"
#include "Warrior_GameplayTags.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Characters/Warrior_HeroCharacter.h"
#include "Components/SizeBox.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Widgets/Warrior_WidgetBase.h"
#include "Controllers/Warrior_HeroController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UWarrior_Hero_GA_TargetLock::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                  const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                  const FGameplayEventData* TriggerEventData)
{
	TryLockOnTarget();
	InitTargetLockMovement();
	InitTargetLockMappingContext();
	
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
}

void UWarrior_Hero_GA_TargetLock::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	ResetTargetLockMovement();
	ResetTargetLockMappingContext();
	CleanUp();
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UWarrior_Hero_GA_TargetLock::OnTargetLockTick(float DeltaTime)
{
	if (!TargetLockedActor || 
		UWarrior_FunctionLibrary::NativeDoesActorHaveTag(TargetLockedActor, WarriorGameplayTags::Shared_Status_Dead) ||
		UWarrior_FunctionLibrary::NativeDoesActorHaveTag(GetHeroCharacterFromActorInfo(), WarriorGameplayTags::Shared_Status_Dead))
	{
		CancelTargetLockAbility();
		return;
	}
	
	SetTargetLockWidgetPosition();
	
	const bool bShouldOverrideRotation = !UWarrior_FunctionLibrary::NativeDoesActorHaveTag(GetHeroCharacterFromActorInfo(), WarriorGameplayTags::Player_Status_Rolling);
			
	if (bShouldOverrideRotation)
	{
		FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(GetHeroCharacterFromActorInfo()->GetActorLocation(), TargetLockedActor->GetActorLocation());
	
		LookAtRot -= FRotator(TargetLockCameraOffsetDistance, 0.f, 0.f);
		const FRotator CurrentControlRot = GetHeroControllerFromActorInfo()->GetControlRotation();
		const FRotator TargetRot = FMath::RInterpTo(CurrentControlRot, LookAtRot, DeltaTime, TargetLockRotationInterpSpeed);
	
		GetHeroControllerFromActorInfo()->SetControlRotation(FRotator(TargetRot.Pitch, TargetRot.Yaw, 0.f));
		GetHeroCharacterFromActorInfo()->SetActorRotation(FRotator(0.f, TargetRot.Yaw, 0.f));
	}
}

AActor* UWarrior_Hero_GA_TargetLock::GetFarthestAngleTargetFromActors(const TArray<AActor*>& InActors)
{
	if (!TargetLockedActor) return nullptr;

	const FVector PlayerLocation = GetHeroCharacterFromActorInfo()->GetActorLocation();
	const FVector ToTarget = (TargetLockedActor->GetActorLocation() - PlayerLocation).GetSafeNormal2D();

	AActor* FarthestActor = nullptr;
	float MaxAngle = -1.f;

	for (AActor* Actor : InActors)
	{
		if (!Actor) continue;

		const FVector ToActor = (Actor->GetActorLocation() - PlayerLocation).GetSafeNormal2D();
		const float Angle = FMath::Acos(FMath::Clamp(FVector::DotProduct(ToTarget, ToActor), -1.f, 1.f));

		if (Angle > MaxAngle)
		{
			MaxAngle = Angle;
			FarthestActor = Actor;
		}
	}

	return FarthestActor;
}


void UWarrior_Hero_GA_TargetLock::SwitchTarget(const FGameplayTag& InSwitchDirectionTag)
{
	GetAvailableActorsToLock();
	
	TArray<AActor*> ActorsOnLeft;
	TArray<AActor*> ActorsOnRight;
	GetAvailableActorsAroundTarget(ActorsOnLeft, ActorsOnRight);
	
	const bool bSwitchRight = InSwitchDirectionTag == WarriorGameplayTags::Player_Event_SwitchTarget_Right;

	const TArray<AActor*>& SameSideActors = bSwitchRight ? ActorsOnRight : ActorsOnLeft;
	const TArray<AActor*>& OppositeSideActors = bSwitchRight ? ActorsOnLeft : ActorsOnRight;

	AActor* NewTargetToLock = GetNearestTargetFromAvailableActors(SameSideActors);

	if (!NewTargetToLock)
	{
		NewTargetToLock = GetFarthestAngleTargetFromActors(OppositeSideActors);
	}
	
	if (NewTargetToLock)
	{
		TargetLockedActor = NewTargetToLock;
	}
}

void UWarrior_Hero_GA_TargetLock::TryLockOnTarget()
{
	GetAvailableActorsToLock();
	
	if (AvailableActorsToLock.IsEmpty())
	{
		CancelTargetLockAbility();
		return;
	}
	
	TargetLockedActor = GetNearestTargetFromAvailableActors(AvailableActorsToLock);
	if (TargetLockedActor)
	{
		DrawTargetLockWidget();
		SetTargetLockWidgetPosition();
	}
	else
	{
		CancelTargetLockAbility();
	}
}

void UWarrior_Hero_GA_TargetLock::GetAvailableActorsToLock()
{
	AvailableActorsToLock.Empty();
	TArray<FHitResult> BoxTraceHits;
	
	UKismetSystemLibrary::BoxTraceMultiForObjects(
		GetHeroCharacterFromActorInfo(),
		GetHeroCharacterFromActorInfo()->GetActorLocation(),
		GetHeroCharacterFromActorInfo()->GetActorLocation() + GetHeroCharacterFromActorInfo()->GetActorForwardVector() * TraceBoxDistance,
		TraceBoxSize / 2.f,
		GetHeroCharacterFromActorInfo()->GetActorForwardVector().ToOrientationRotator(),
		BoxTraceChannel,
		false,
		TArray<AActor*>(),
		bShowPersistentDebugShape ? EDrawDebugTrace::Persistent : EDrawDebugTrace::None,
		BoxTraceHits,
		true
		);

	for (const FHitResult& HitResult : BoxTraceHits)
	{
		if (AActor* HitActor = HitResult.GetActor())
		{
			AvailableActorsToLock.AddUnique(HitActor);
		}
	}
}

AActor* UWarrior_Hero_GA_TargetLock::GetNearestTargetFromAvailableActors(const TArray<AActor*>& InAvailableActors)
{
	float ClosestDistance = 0.f;
	return UGameplayStatics::FindNearestActor(GetHeroCharacterFromActorInfo()->GetActorLocation(), InAvailableActors, ClosestDistance);
}

void UWarrior_Hero_GA_TargetLock::GetAvailableActorsAroundTarget(TArray<AActor*>& OutActorsOnLeft, TArray<AActor*>& OutActorsOnRight)
{
	if (!TargetLockedActor || AvailableActorsToLock.IsEmpty())
	{
		CancelTargetLockAbility();
		return;
	}
	
	const FVector PlayerLocation = GetHeroCharacterFromActorInfo()->GetActorLocation();
	const FVector PlayerToTargetNormalized = (TargetLockedActor->GetActorLocation() - PlayerLocation).GetSafeNormal();
	
	for (AActor* AvailableActor : AvailableActorsToLock)
	{
		if (!AvailableActor || AvailableActor == TargetLockedActor) continue;
		
		const FVector PlayerToAvailableNormalized = (AvailableActor->GetActorLocation() - PlayerLocation).GetSafeNormal();
		
		const FVector CrossResult = FVector::CrossProduct(PlayerToTargetNormalized, PlayerToAvailableNormalized);
	
		if (CrossResult.Z > 0.f)
		{
			OutActorsOnRight.AddUnique(AvailableActor);
		}
		else
		{
			OutActorsOnLeft.AddUnique(AvailableActor);
		}
	}
}

void UWarrior_Hero_GA_TargetLock::DrawTargetLockWidget()
{
	if (!TargetLockWidget)
	{
		check(TargetLockWidgetClass);
        TargetLockWidget = CreateWidget<UWarrior_WidgetBase>(GetHeroControllerFromActorInfo(), TargetLockWidgetClass);
        
        check(TargetLockWidget);
        TargetLockWidget->AddToViewport();
	}
}

void UWarrior_Hero_GA_TargetLock::SetTargetLockWidgetPosition()
{
	if (!TargetLockWidget || !TargetLockedActor)
	{
		CancelTargetLockAbility();
		return;
	}
	
	FVector2D ScreenPosition;
	UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
		GetHeroControllerFromActorInfo(),
		TargetLockedActor->GetActorLocation(),
		ScreenPosition,
		true
	);
	
	if (TargetLockedWidgetSize == FVector2D::ZeroVector)
	{
		TargetLockWidget->WidgetTree->ForEachWidget(
        	[this](UWidget* FoundWidget)
        	{
        		if (USizeBox* FoundSizeBox = Cast<USizeBox>(FoundWidget))
        		{
        			TargetLockedWidgetSize.X = FoundSizeBox->GetWidthOverride();
        			TargetLockedWidgetSize.Y = FoundSizeBox->GetHeightOverride();
        		}	
        	});
	}
	
	ScreenPosition -= (TargetLockedWidgetSize / 2.f);
	
	TargetLockWidget->SetPositionInViewport(ScreenPosition, false);
}

void UWarrior_Hero_GA_TargetLock::InitTargetLockMovement()
{
	CachedDefaultMaxWalkSpeed = GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed;
	GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = TargetLockMaxWalkSpeed;
}

void UWarrior_Hero_GA_TargetLock::InitTargetLockMappingContext()
{
	const ULocalPlayer* HeroLocalPlayer = GetHeroControllerFromActorInfo()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(HeroLocalPlayer);

	check(Subsystem);
	
	Subsystem->AddMappingContext(TargetLockMappingContext, 3);

}

void UWarrior_Hero_GA_TargetLock::ResetTargetLockMappingContext()
{
	if (!GetHeroControllerFromActorInfo()) return;
	
	const ULocalPlayer* HeroLocalPlayer = GetHeroControllerFromActorInfo()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(HeroLocalPlayer);

	check(Subsystem);
	Subsystem->RemoveMappingContext(TargetLockMappingContext);
}

void UWarrior_Hero_GA_TargetLock::CancelTargetLockAbility()
{
	CancelAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true);
}

void UWarrior_Hero_GA_TargetLock::CleanUp()
{
	AvailableActorsToLock.Empty();
	TargetLockedActor = nullptr;
	
	if (TargetLockWidget)
	{
		TargetLockWidget->RemoveFromParent();
	}
	
	TargetLockWidget = nullptr;
	TargetLockedWidgetSize = FVector2D::ZeroVector;
	CachedDefaultMaxWalkSpeed = 0.f;
}

void UWarrior_Hero_GA_TargetLock::ResetTargetLockMovement()
{
	if (CachedDefaultMaxWalkSpeed > 0.f)
	{
		GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = CachedDefaultMaxWalkSpeed;
	}
}














