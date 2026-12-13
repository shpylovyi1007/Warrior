// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "PawnUIComponent.h"
#include "EnemyUIComponent.generated.h"


class UWarrior_WidgetBase;

UCLASS()
class WARRIOR_API UEnemyUIComponent : public UPawnUIComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void RegisterEnemyDrawnWidget(UWarrior_WidgetBase* InWidgetToRegister);
	
	UFUNCTION(BlueprintCallable)
	void RemoveEnemyDrawnWidget();
	
private:
	UPROPERTY()
	TArray<UWarrior_WidgetBase*> EnemyDrawnWidgets;
	
	
};
