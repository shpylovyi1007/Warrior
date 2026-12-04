// Yevhenii Shpylovyi All Rights Reserved


#include "Controllers/Warrior_HeroController.h"

AWarrior_HeroController::AWarrior_HeroController()
{
	HeroTeamId = FGenericTeamId(0);
}

FGenericTeamId AWarrior_HeroController::GetGenericTeamId() const
{
	return HeroTeamId;
}
