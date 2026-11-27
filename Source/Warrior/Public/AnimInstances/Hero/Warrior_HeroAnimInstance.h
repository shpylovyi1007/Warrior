// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/Warrior_CharacterAnimInstance.h"
#include "Warrior_HeroAnimInstance.generated.h"

class AWarrior_HeroCharacter;
/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_HeroAnimInstance : public UWarrior_CharacterAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
	
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|References")
	AWarrior_HeroCharacter* OwningHeroCharacter;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bShouldEnterRelaxState;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float EnterRelaxStateThreshold = 7.f;
	
	float IdleElpasedTime;
};
