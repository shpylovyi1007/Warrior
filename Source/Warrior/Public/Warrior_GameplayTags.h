// Yevhenii Shpylovyi All Rights Reserved

#pragma once

#include "NativeGameplayTags.h"

namespace WarriorGameplayTags
{
	/** Input Tags **/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_EquipWeapon)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_UnequipWeapon)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_LightAttack_Sword)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_HeavyAttack_Sword)
	
	
	/** Player Tags **/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Equip_Sword)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Unequip_Sword)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Attack_Light_Sword)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Attack_Heavy_Sword)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Weapon_Sword)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Event_Equip_Sword)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Event_Unequip_Sword)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Status_JumpToFinisher)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_SetByCaller_AttackType_Light)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_SetByCaller_AttackType_Heavy)
	
	
	/** Enemy Tags **/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Weapon)
	
	
	/** Shared Tags **/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Event_MeleeHit)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_SetByCaller_BaseDamage)

}


