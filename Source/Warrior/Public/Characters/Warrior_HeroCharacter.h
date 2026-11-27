// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Warrior_BaseCharacter.h"
#include "Warrior_HeroCharacter.generated.h"

UCLASS()
class WARRIOR_API AWarrior_HeroCharacter : public AWarrior_BaseCharacter
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;


};
