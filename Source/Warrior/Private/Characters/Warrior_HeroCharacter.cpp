// Yevhenii Shpylovyi All Rights Reserved


#include "Characters/Warrior_HeroCharacter.h"

#include "EnhancedInputSubsystems.h"
#include "Warrior_FunctionLibrary.h"
#include "Warrior_GameplayTags.h"
#include "AbilitySystem/Warrior_AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/Combat/HeroCombatComponent.h"
#include "Components/Input/Warrior_InputComponent.h"
#include "Components/UI/HeroUIComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"


AWarrior_HeroCharacter::AWarrior_HeroCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 200.f;
	CameraBoom->SocketOffset = FVector(0.0f, 55.f, 65.f);
	CameraBoom->bUsePawnControlRotation = true;
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = false;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	
	HeroCombatComponent = CreateDefaultSubobject<UHeroCombatComponent>("HeroCombatComponent");
	HeroUIComponent = CreateDefaultSubobject<UHeroUIComponent>("HeroUIComponent");
}

void AWarrior_HeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (!CharacterStartUpData.IsNull())
	{
		if (UDataAsset_StartUpDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(WarriorAbilitySystemComponent);
		}
	}
}

UPawnCombatComponent* AWarrior_HeroCharacter::GetPawnCombatComponent() const
{
	return HeroCombatComponent;
}

UPawnUIComponent* AWarrior_HeroCharacter::GetPawnUIComponent() const
{
	return HeroUIComponent;
}

UHeroUIComponent* AWarrior_HeroCharacter::GetHeroUIComponent() const
{
	return HeroUIComponent;
}

void AWarrior_HeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	checkf(InputConfigDataAsset, TEXT("Forgot to assign a valid data asset as input config"));
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer(); 
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	
	check(Subsystem);
	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);
	UWarrior_InputComponent* Warrior_InputComponent = CastChecked<UWarrior_InputComponent>(PlayerInputComponent);
	
	Warrior_InputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::InputMove);
	Warrior_InputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Move, ETriggerEvent::Completed, this, &ThisClass::InputMoveCompleted);
	Warrior_InputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::InputLook);
	Warrior_InputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_FreeLook, ETriggerEvent::Started, this, &ThisClass::InputFreeLookStarted);
	Warrior_InputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_FreeLook, ETriggerEvent::Completed, this, &ThisClass::InputFreeLookCompleted);

	Warrior_InputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_SwitchTarget, ETriggerEvent::Triggered, this, &ThisClass::InputSwitchTargetTriggered);

	Warrior_InputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ThisClass::Input_AbilityPressed, &AWarrior_HeroCharacter::Input_AbilityReleased);
	
}

void AWarrior_HeroCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWarrior_HeroCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (!bReturningCamera || !Controller) return;
	
	if (UWarrior_FunctionLibrary::NativeDoesActorHaveTag(this, WarriorGameplayTags::Player_Status_TargetLock))
	{
		FinishFreeLook();
		return;
	}
	
	const FRotator Current = Controller->GetControlRotation();
	const FRotator Target(Current.Pitch, FreeLookYaw, Current.Roll);
	const FRotator NewRotation = FMath::RInterpTo(Current, Target, DeltaSeconds, FreeLookReturnSpeed);
	Controller->SetControlRotation(NewRotation);
	
	if (FMath::Abs(FMath::FindDeltaAngleDegrees(NewRotation.Yaw, FreeLookYaw)) < 0.5f)
	{
		FinishFreeLook();
	}
}

void AWarrior_HeroCharacter::InputMove(const FInputActionValue& InputActionValue)
{
	GetCharacterMovement()->bUseControllerDesiredRotation = !bFreeLook;
	
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.f, bFreeLook ? FreeLookYaw : Controller->GetControlRotation().Yaw, 0.f);
	
	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection, MovementVector.Y);
	}
	
	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AWarrior_HeroCharacter::InputMoveCompleted(const FInputActionValue& InputActionValue)
{
	GetCharacterMovement()->bUseControllerDesiredRotation = false;
}

void AWarrior_HeroCharacter::InputLook(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();
	if (LookAxisVector.X != 0.f && !bReturningCamera)
	{
		AddControllerYawInput(LookAxisVector.X);
	}
	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AWarrior_HeroCharacter::InputFreeLookStarted(const FInputActionValue& InputActionValue)
{
	if (UWarrior_FunctionLibrary::NativeDoesActorHaveTag(this, WarriorGameplayTags::Player_Status_TargetLock)) return;
	
	if (!bReturningCamera)
	{
		FreeLookYaw = Controller->GetControlRotation().Yaw;
	}
	
	bFreeLook = true;
	bReturningCamera = false;
	SetActorTickEnabled(false);
	GetCharacterMovement()->bUseControllerDesiredRotation = false;
}

void AWarrior_HeroCharacter::InputFreeLookCompleted(const FInputActionValue& InputActionValue)
{
	if (!bFreeLook) return;
	
	bReturningCamera = true;
	SetActorTickEnabled(true);
}

void AWarrior_HeroCharacter::FinishFreeLook()
{
	bReturningCamera = false;
	bFreeLook = false;
	SetActorTickEnabled(false);
}

void AWarrior_HeroCharacter::InputSwitchTargetTriggered(const FInputActionValue& InputActionValue)
{
	const float WheelValue = InputActionValue.Get<float>();

	if (FMath::IsNearlyZero(WheelValue))
	{
		return;
	}

	FGameplayEventData Data;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		this,
		WheelValue > 0.f
			? WarriorGameplayTags::Player_Event_SwitchTarget_Right
			: WarriorGameplayTags::Player_Event_SwitchTarget_Left,
		Data
	);
	
	const float Now = GetWorld()->GetTimeSeconds();
	if (Now - LastSwitchTargetTime < SwitchTargetCooldown) return;
	LastSwitchTargetTime = Now;
}

void AWarrior_HeroCharacter::Input_AbilityPressed(FGameplayTag InInputTag)
{
	WarriorAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void AWarrior_HeroCharacter::Input_AbilityReleased(FGameplayTag InInputTag)
{
	WarriorAbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}



