// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/PlayerController.h"
#include "Warrior_HeroController.generated.h"

/**
 * 
 */
UCLASS()
class WARRIOR_API AWarrior_HeroController : public APlayerController, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:
	AWarrior_HeroController();
	
	//~ Begin GenericTeamAgentInterface Interface.
	virtual FGenericTeamId GetGenericTeamId() const override;
	//~ End GenericTeamAgentInterface Interface
	
private:
	FGenericTeamId HeroTeamId;
};
