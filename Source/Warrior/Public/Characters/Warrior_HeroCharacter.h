// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Warrior_BaseCharacter.h"
#include "Warrior_HeroCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class WARRIOR_API AWarrior_HeroCharacter : public AWarrior_BaseCharacter
{
	GENERATED_BODY()

public:
	AWarrior_HeroCharacter();
	
	
protected:
	virtual void BeginPlay() override;

private:
	
#pragma region Components
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
#pragma endregion
};
