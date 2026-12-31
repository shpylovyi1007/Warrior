// Yevhenii Shpylovyi All Rights Reserved


#include "AbilitySystem/Abilities/Warrior_Hero_GA_Aiming.h"

#include "EnhancedInputSubsystems.h"
#include "Warrior_GameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystem/AbilityTasks/AbilityTask_ExecuteTaskOnTick.h"
#include "Characters/Warrior_HeroCharacter.h"
#include "Controllers/Warrior_HeroController.h"
#include "GameFramework/CharacterMovementComponent.h"

void UWarrior_Hero_GA_Aiming::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	InitAimingMovement();
	InitAimingMappingContext();
	
	UAbilityTask_WaitGameplayEvent* WaitStartAiming = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this,
		WarriorGameplayTags::Player_Event_StartAiming,
		nullptr,  
		true,     
		true      
	);	
	WaitStartAiming->EventReceived.AddDynamic(this, &ThisClass::OnStartAimingEventReceived);
	WaitStartAiming->ReadyForActivation();
	
	UAbilityTask_ExecuteTaskOnTick* TickTask = UAbilityTask_ExecuteTaskOnTick::ExecuteTaskOnTick(this);
	TickTask->OnAbilityTaskTick.AddDynamic(this, &ThisClass::OnAimingTick);
	TickTask->ReadyForActivation();
	
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UWarrior_Hero_GA_Aiming::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	ResetAimingMovement();
	ResetAimingMappingContext();
	CleanUp();
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UWarrior_Hero_GA_Aiming::InitAimingMovement()
{
	CachedDefaultMaxWalkSpeed = GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed;
	GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = AimingMaxWalkSpeed;
	
	if (APlayerCameraManager* CameraManager = GetHeroControllerFromActorInfo()->PlayerCameraManager)
	{
		CameraManager->ViewPitchMin = AimingPitchMin;
		CameraManager->ViewPitchMax = AimingPitchMax;
	}
}

void UWarrior_Hero_GA_Aiming::ResetAimingMovement()
{
	if (CachedDefaultMaxWalkSpeed > 0.f)
	{
		GetHeroCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = CachedDefaultMaxWalkSpeed;
	}
	
	AWarrior_HeroController* HeroController = GetHeroControllerFromActorInfo();
	if (HeroController && HeroController->PlayerCameraManager)
	{
		APlayerCameraManager* CameraManager = HeroController->PlayerCameraManager;
		const APlayerCameraManager* Defaults = CameraManager->GetClass()->GetDefaultObject<APlayerCameraManager>();
	
		CameraManager->ViewYawMin = Defaults->ViewYawMin;
		CameraManager->ViewYawMax = Defaults->ViewYawMax;
		CameraManager->ViewPitchMin = Defaults->ViewPitchMin;
		CameraManager->ViewPitchMax = Defaults->ViewPitchMax;
	}
}

void UWarrior_Hero_GA_Aiming::InitAimingMappingContext()
{
	const ULocalPlayer* HeroLocalPlayer = GetHeroControllerFromActorInfo()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(HeroLocalPlayer);

	check(Subsystem);
	
	Subsystem->AddMappingContext(AimingMappingContext, 3);
}

void UWarrior_Hero_GA_Aiming::ResetAimingMappingContext()
{
	if (!GetHeroControllerFromActorInfo()) return;
	
	const ULocalPlayer* HeroLocalPlayer = GetHeroControllerFromActorInfo()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(HeroLocalPlayer);

	check(Subsystem);
	Subsystem->RemoveMappingContext(AimingMappingContext);
}

void UWarrior_Hero_GA_Aiming::DrawAimingWidget()
{
	if (!AimingWidget)
	{
		check(AimingWidgetClass);
		
		AimingWidget = CreateWidget<UWarrior_WidgetBase>(GetHeroControllerFromActorInfo(), AimingWidgetClass);
		AimingWidget->AddToViewport();
	}
}

void UWarrior_Hero_GA_Aiming::OnStartAimingEventReceived(FGameplayEventData Payload)
{
	DrawAimingWidget();
}

void UWarrior_Hero_GA_Aiming::OnAimingTick(float DeltaTime)
{
	APlayerCameraManager* CameraManager = GetHeroControllerFromActorInfo()->PlayerCameraManager;
	if (!CameraManager) return;
	
	const float ActorYaw = GetHeroCharacterFromActorInfo()->GetActorRotation().Yaw;
	CameraManager->ViewYawMin = ActorYaw - AimingYawLimitLeft;
	CameraManager->ViewYawMax = ActorYaw + AimingYawLimitRight;
}


void UWarrior_Hero_GA_Aiming::CleanUp()
{
	if (AimingWidget)
	{
		AimingWidget->RemoveFromParent();
	}
	AimingWidget = nullptr;
	CachedDefaultMaxWalkSpeed = 0.f;
}



