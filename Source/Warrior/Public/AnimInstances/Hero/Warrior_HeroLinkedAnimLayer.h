// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/Warrior_BaseAnimInstance.h"
#include "Warrior_HeroLinkedAnimLayer.generated.h"

class UWarrior_HeroAnimInstance;
/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_HeroLinkedAnimLayer : public UWarrior_BaseAnimInstance
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintPure, meta = (BlueprintThreadSafe))
	UWarrior_HeroAnimInstance* GetHeroAnimInstance() const;
	
};
