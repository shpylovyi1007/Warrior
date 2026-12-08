// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Abilities/Warrior_Hero_GA_TargetLock.h"

#include "WarriorDebugHelper.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Characters/Warrior_HeroCharacter.h"
#include "Components/SizeBox.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Widgets/Warrior_WidgetBase.h"
#include "Controllers/Warrior_HeroController.h"

void UWarrior_Hero_GA_TargetLock::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                  const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                  const FGameplayEventData* TriggerEventData)
{
	TryLockOnTarget();
	
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
}

void UWarrior_Hero_GA_TargetLock::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	CleanUp();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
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













