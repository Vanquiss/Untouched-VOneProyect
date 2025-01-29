// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemInstance.h"

#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "Net/UnrealNetwork.h"

#if UE_WITH_IRIS
#include "Iris/ReplicationSystem/ReplicationFragmentUtil.h"
#endif // UE_WITH_IRIS



class FLifetimeProperty;

UVOneInventoryItemInstance::UVOneInventoryItemInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UVOneInventoryItemInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, StatTags);
	DOREPLIFETIME(ThisClass, ItemDef);
}

#if UE_WITH_IRIS
int32 UVOneInventoryItemInstance::AddStackToCurrentStack(int32 StackToAdd)
{
	int32 CurrentStackSizeCopy = CurrentStackSize;
	int32 StackSizeAux = CurrentStackSizeCopy + StackToAdd;

	int32 Remainder = 0;

	if(StackSizeAux < MaxStackSize)
	{
		CurrentStackSize =  CurrentStackSize + StackToAdd;
	}
	
	if(StackSizeAux > MaxStackSize)
	{
		Remainder = StackSizeAux - MaxStackSize;
		CurrentStackSize = MaxStackSize;
	}

	if(StackSizeAux == MaxStackSize)
	{
		CurrentStackSize = MaxStackSize;
	}
	
	return Remainder;
}


int32 UVOneInventoryItemInstance::SubstrackStackToCurrentStack(int32 StackToSubstract)
{
	int32 CurrentStackSizeCopy = CurrentStackSize;
	int32 StackSizeAux = CurrentStackSizeCopy - StackToSubstract;

	int32 Remainder = 0;

	if(StackSizeAux > 0)
	{
		CurrentStackSize =  CurrentStackSize - StackToSubstract;
	}
	
	if(StackSizeAux < 0)
	{
		//El resto es el numero negactivo de la resta y el actual queda en 0
		Remainder = StackSizeAux;
		CurrentStackSize = 0;
	}

	if(StackSizeAux == 0)
	{
		CurrentStackSize = 0;
	}
	
	return Remainder;
}


void UVOneInventoryItemInstance::RegisterReplicationFragments(UE::Net::FFragmentRegistrationContext& Context, UE::Net::EFragmentRegistrationFlags RegistrationFlags)
{
	using namespace UE::Net;

	// Build descriptors and allocate PropertyReplicationFragments for this object
	FReplicationFragmentUtil::CreateAndRegisterFragmentsForObject(this, Context, RegistrationFlags);
}
#endif // UE_WITH_IRIS

void UVOneInventoryItemInstance::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.AddStack(Tag, StackCount);
}

void UVOneInventoryItemInstance::RemoveStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.RemoveStack(Tag, StackCount);
}

int32 UVOneInventoryItemInstance::GetStatTagStackCount(FGameplayTag Tag) const
{
	return StatTags.GetStackCount(Tag);
}

bool UVOneInventoryItemInstance::HasStatTag(FGameplayTag Tag) const
{
	return StatTags.ContainsTag(Tag);
}

void UVOneInventoryItemInstance::SetItemDef(TSubclassOf<UVOneInventoryItemDefinition> InDef)
{
	ItemDef = InDef;
}

const UVOneInventoryItemFragment* UVOneInventoryItemInstance::FindFragmentByClass(TSubclassOf<UVOneInventoryItemFragment> FragmentClass) const
{
	if ((ItemDef != nullptr) && (FragmentClass != nullptr))
	{
		return GetDefault<UVOneInventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
	}

	return nullptr;
}
