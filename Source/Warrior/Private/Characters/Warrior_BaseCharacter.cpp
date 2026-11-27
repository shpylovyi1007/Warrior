// Yevhenii Shpylovyi All Rights Reserved


#include "Characters/Warrior_BaseCharacter.h"

AWarrior_BaseCharacter::AWarrior_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	
	GetMesh()->bReceivesDecals = false;
}

 

