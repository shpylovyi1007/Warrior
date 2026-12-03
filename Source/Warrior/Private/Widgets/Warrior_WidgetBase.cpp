// Yevhenii Shpylovyi All Rights Reserved


#include "Widgets/Warrior_WidgetBase.h"

#include "Interfaces/PawnUIInterface.h"

void UWarrior_WidgetBase::InitEnemyCreatedWidget(AActor* OwningEnemyActor)
{
	if (IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(OwningEnemyActor))
	{
		if(UEnemyUIComponent* EnemyUIComponent = PawnUIInterface->GetEnemyUIComponent())
		{
			OnOwningEnemyUIComponentInitialized(EnemyUIComponent);
		}
	}
}

void UWarrior_WidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(GetOwningPlayerPawn()))
	{
		if(UHeroUIComponent* HeroUIComponent = PawnUIInterface->GetHeroUIComponent())
		{
			OnOwningHeroUIComponentInitialized(HeroUIComponent);
		}
	}
}
