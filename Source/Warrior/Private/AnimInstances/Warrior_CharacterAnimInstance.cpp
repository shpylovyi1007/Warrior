// Yevhenii Shpylovyi All Rights Reserved


#include "AnimInstances/Warrior_CharacterAnimInstance.h"

#include "KismetAnimationLibrary.h"
#include "Characters/Warrior_BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UWarrior_CharacterAnimInstance::NativeInitializeAnimation()
{
	OwningCharacter = Cast<AWarrior_BaseCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UWarrior_CharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent) return;
	
	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0.f;
	
	LocomotionDirection = UKismetAnimationLibrary::CalculateDirection(OwningCharacter->GetVelocity(), OwningCharacter->GetActorRotation());



}
