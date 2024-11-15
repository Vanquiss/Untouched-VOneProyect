// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Inventory/IVOnePickupable.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryManagerComponent.h"


// Add default functionality here for any IIVOnePickupable functions that are not pure virtual.
class UActorComponent;

UVOnePickupableStatics::UVOnePickupableStatics()
	: Super(FObjectInitializer::Get())
{
}

TScriptInterface<IIVOnePickupable> UVOnePickupableStatics::GetFirstPickupableFromActor(AActor* Actor)
{
	// If the actor is directly pickupable, return that.
	TScriptInterface<IIVOnePickupable> PickupableActor(Actor);
	if (PickupableActor)
	{
		return PickupableActor;
	}

	// If the actor isn't pickupable, it might have a component that has a pickupable interface.
	TArray<UActorComponent*> PickupableComponents = Actor ? Actor->GetComponentsByInterface(UIVOnePickupable::StaticClass()) : TArray<UActorComponent*>();
	if (PickupableComponents.Num() > 0)
	{
		// Get first pickupable, if the user needs more sophisticated pickup distinction, will need to be solved elsewhere.
		return TScriptInterface<IIVOnePickupable>(PickupableComponents[0]);
	}

	return TScriptInterface<IIVOnePickupable>();
}

void UVOnePickupableStatics::AddPickupToInventory(UVOneInventoryManagerComponent* InventoryComponent, TScriptInterface<IIVOnePickupable> Pickup)
{
	if (InventoryComponent && Pickup)
	{
		const FVOneInventoryPickup& PickupInventory = Pickup->GetPickupInventory();

		for (const FVOnePickupTemplate& Template : PickupInventory.Templates)
		{
			InventoryComponent->AddItemDefinition(Template.ItemDef, Template.StackCount);
		}

		for (const FVOnePickupInstance& Instance : PickupInventory.Instances)
		{
			//InventoryComponent->AddItemInstance(Instance.Item);
		}
	}
}