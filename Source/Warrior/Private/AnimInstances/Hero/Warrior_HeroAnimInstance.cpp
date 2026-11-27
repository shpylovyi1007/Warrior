// Yevhenii Shpylovyi All Rights Reserved


#include "AnimInstances/Hero/Warrior_HeroAnimInstance.h"

#include "Characters/Warrior_HeroCharacter.h"

void UWarrior_HeroAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	if (OwningCharacter)
	{
		OwningHeroCharacter = Cast<AWarrior_HeroCharacter>(OwningCharacter);
	}
}

void UWarrior_HeroAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	
	if (bHasAcceleration)
	{
		IdleElpasedTime = 0.f;
		bShouldEnterRelaxState = false;
	}
	else
	{
		IdleElpasedTime += DeltaSeconds;
		bShouldEnterRelaxState = (IdleElpasedTime >= EnterRelaxStateThreshold);
		
	}
}
