// Yevhenii Shpylovyi All Rights Reserved


#include "AnimInstances/Hero/Warrior_HeroLinkedAnimLayer.h"

#include "AnimInstances/Hero/Warrior_HeroAnimInstance.h"

UWarrior_HeroAnimInstance* UWarrior_HeroLinkedAnimLayer::GetHeroAnimInstance() const
{
	return Cast<UWarrior_HeroAnimInstance>(GetOwningComponent()->GetAnimInstance());
}
