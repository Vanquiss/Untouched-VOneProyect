// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryFragmentSetStats.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemInstance.h"


void UVOneInventoryFragmentSetStats::OnInstanceCreated(UVOneInventoryItemInstance* Instance) const
{
	for (const auto& KVP : InitialItemStats)
	{
		Instance->AddStatTagStack(KVP.Key, KVP.Value);
	}
}

int32 UVOneInventoryFragmentSetStats::GetItemStatByTag(FGameplayTag Tag) const
{
	if (const int32* StatPtr = InitialItemStats.Find(Tag))
	{
		return *StatPtr;
	}

	return 0;
}
