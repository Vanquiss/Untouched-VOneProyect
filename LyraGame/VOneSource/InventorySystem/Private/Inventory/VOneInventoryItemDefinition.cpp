// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "Templates/SubclassOf.h"
#include "UObject/ObjectPtr.h"

//////////////////////////////////////////////////////////////////////
// UVOneInventoryItemDefinition

UVOneInventoryItemDefinition::UVOneInventoryItemDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

const UVOneInventoryItemFragment* UVOneInventoryItemDefinition::FindFragmentByClass(TSubclassOf<UVOneInventoryItemFragment> FragmentClass) const
{
	if (FragmentClass != nullptr)
	{
		for (UVOneInventoryItemFragment* Fragment : Fragments)
		{
			if (Fragment && Fragment->IsA(FragmentClass))
			{
				return Fragment;
			}
		}
	}

	return nullptr;
}

//////////////////////////////////////////////////////////////////////
// UVOneInventoryItemDefinition

const UVOneInventoryItemFragment* UVOneInventoryFunctionLibrary::FindItemDefinitionFragment(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, TSubclassOf<UVOneInventoryItemFragment> FragmentClass)
{
	if ((ItemDef != nullptr) && (FragmentClass != nullptr))
	{
		return GetDefault<UVOneInventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
	}
	return nullptr;
}

