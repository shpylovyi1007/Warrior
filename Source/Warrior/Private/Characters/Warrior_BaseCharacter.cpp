// Yevhenii Shpylovyi All Rights Reserved


#include "Characters/Warrior_BaseCharacter.h"

#include "MotionWarpingComponent.h"
#include "AbilitySystem/Warrior_AbilitySystemComponent.h"
#include "AbilitySystem/Warrior_AttributeSet.h"

AWarrior_BaseCharacter::AWarrior_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	
	GetMesh()->bReceivesDecals = false;
	
	WarriorAbilitySystemComponent = CreateDefaultSubobject<UWarrior_AbilitySystemComponent>("AbilitySystemComponent");
	WarriorAttributeSet = CreateDefaultSubobject<UWarrior_AttributeSet>("AttributeSet");
	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>("MotionWarpingComponent");
}

UAbilitySystemComponent* AWarrior_BaseCharacter::GetAbilitySystemComponent() const
{
	return GetWarriorAbilitySystemComponent();
}

void AWarrior_BaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (WarriorAbilitySystemComponent)
	{
		WarriorAbilitySystemComponent->InitAbilityActorInfo(this, this);
		
		ensureMsgf(!CharacterStartUpData.IsNull(), TEXT("Forgot to assign startup data to %s"), *GetName());
	}
}

UPawnCombatComponent* AWarrior_BaseCharacter::GetPawnCombatComponent() const
{
	return nullptr;
}

UPawnUIComponent* AWarrior_BaseCharacter::GetPawnUIComponent() const
{
	return nullptr;
}

 

