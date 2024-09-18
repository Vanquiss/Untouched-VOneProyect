// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Equipment/VOneGameplayAbilityFromEquipment.h"
#include "VOneSource/InventorySystem/Public/Equipment/VOneEquipmentInstance.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemInstance.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif


UVOneGameplayAbilityFromEquipment::UVOneGameplayAbilityFromEquipment(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

UVOneEquipmentInstance* UVOneGameplayAbilityFromEquipment::GetAssociatedEquipment() const
{
	if (FGameplayAbilitySpec* Spec = UGameplayAbility::GetCurrentAbilitySpec())
	{
		return Cast<UVOneEquipmentInstance>(Spec->SourceObject.Get());
	}

	return nullptr;
}

UVOneInventoryItemInstance* UVOneGameplayAbilityFromEquipment::GetAssociatedItem() const
{
	if (UVOneEquipmentInstance* Equipment = GetAssociatedEquipment())
	{
		return Cast<UVOneInventoryItemInstance>(Equipment->GetInstigator());
	}
	return nullptr;
}


#if WITH_EDITOR
EDataValidationResult UVOneGameplayAbilityFromEquipment::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	if (InstancingPolicy == EGameplayAbilityInstancingPolicy::NonInstanced)
	{
		Context.AddError(NSLOCTEXT("Lyra", "EquipmentAbilityMustBeInstanced", "Equipment ability must be instanced"));
		Result = EDataValidationResult::Invalid;
	}

	return Result;
}

#endif
