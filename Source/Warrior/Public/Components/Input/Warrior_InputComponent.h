// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "Warrior_InputComponent.generated.h"

/**
 * 
 */
UCLASS()
class WARRIOR_API UWarrior_InputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	template <class UserObject, typename CallbackFunction>
	void BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunction Function);
	
	template <class UserObject, typename CallbackFunction>
	void BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig, UserObject* ContextObject, CallbackFunction InputPressedFunction, CallbackFunction InputReleasedFunction);
};

template <class UserObject, typename CallbackFunction>
void UWarrior_InputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig,
	const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunction Function)
{
	checkf(InInputConfig, TEXT("Input config data asset is null, can not proceed with binding"));
	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
	{
		BindAction(FoundAction, TriggerEvent, ContextObject, Function);
	}
}

template <class UserObject, typename CallbackFunction>
void UWarrior_InputComponent::BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig,
	UserObject* ContextObject, CallbackFunction InputPressedFunction, CallbackFunction InputReleasedFunction)
{
	checkf(InInputConfig, TEXT("Input config data asset is null, can not proceed with binding"));
	
	for(const FWarriorInputActionConfig& AbilityConfig : InInputConfig->AbilityInputActions)
	{
		if (!AbilityConfig.IsValid()) continue;
		
		BindAction(AbilityConfig.InputAction, ETriggerEvent::Started, ContextObject, InputPressedFunction, AbilityConfig.InputTag);
		BindAction(AbilityConfig.InputAction, ETriggerEvent::Completed, ContextObject, InputReleasedFunction, AbilityConfig.InputTag);
	}
	
}
