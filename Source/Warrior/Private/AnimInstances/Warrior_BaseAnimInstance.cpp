// Yevhenii Shpylovyi All Rights Reserved


#include "AnimInstances/Warrior_BaseAnimInstance.h"

#include "Warrior_FunctionLibrary.h"

bool UWarrior_BaseAnimInstance::DoesOwnerHasTag(FGameplayTag TagToCheck) const
{
	if (APawn* OwningPawn = TryGetPawnOwner())
	{
		return UWarrior_FunctionLibrary::NativeDoesActorHaveTag(OwningPawn, TagToCheck);
	}
	return false;
}
