// Yevhenii Shpylovyi All Rights Reserved


#include "Components/UI/EnemyUIComponent.h"

#include "Widgets/Warrior_WidgetBase.h"


void UEnemyUIComponent::RegisterEnemyDrawnWidget(UWarrior_WidgetBase* InWidgetToRegister)
{
	EnemyDrawnWidgets.Add(InWidgetToRegister);
}

void UEnemyUIComponent::RemoveEnemyDrawnWidget()
{
	if (EnemyDrawnWidgets.IsEmpty()) return;
	
	for (UWarrior_WidgetBase* DrawnWidget : EnemyDrawnWidgets)
	{
		if (DrawnWidget)
		{
			DrawnWidget->RemoveFromParent();
		}
	}
	EnemyDrawnWidgets.Empty();
	
}
