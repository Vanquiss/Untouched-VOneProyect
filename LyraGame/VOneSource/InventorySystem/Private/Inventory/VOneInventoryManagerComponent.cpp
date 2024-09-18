// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryManagerComponent.h"

#include "Engine/ActorChannel.h"
#include "Engine/World.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemInstance.h"
#include "NativeGameplayTags.h"
#include "Net/UnrealNetwork.h"


class FLifetimeProperty;
struct FReplicationFlags;

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Lyra_Inventory_Message_StackChanged, "Lyra.Inventory.Message.StackChanged");




// Sets default values for this component's properties

UVOneInventoryManagerComponent::UVOneInventoryManagerComponent(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
, InventoryList(this)
{
	SetIsReplicatedByDefault(true);
}

// Called when the game starts
void UVOneInventoryManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UVOneInventoryManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

//////////////////////////////////////////////////////////////////////
// FLyraInventoryEntry

FString FVOneInventoryEntry::GetDebugString() const
{
	TSubclassOf<UVOneInventoryItemDefinition> ItemDef;
	if (Instance != nullptr)
	{
		ItemDef = Instance->GetItemDef();
	}

	return FString::Printf(TEXT("%s (%d x %s)"), *GetNameSafe(Instance), StackCount, *GetNameSafe(ItemDef));
}

//////////////////////////////////////////////////////////////////////
// FVOneInventoryList

void FVOneInventoryList::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
	for (int32 Index : RemovedIndices)
	{
		FVOneInventoryEntry& Stack = Entries[Index];
		BroadcastChangeMessage(Stack, /*OldCount=*/ Stack.StackCount, /*NewCount=*/ 0);
		Stack.LastObservedCount = 0;
	}
}

void FVOneInventoryList::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	for (int32 Index : AddedIndices)
	{
		FVOneInventoryEntry& Stack = Entries[Index];
		BroadcastChangeMessage(Stack, /*OldCount=*/ 0, /*NewCount=*/ Stack.StackCount);
		Stack.LastObservedCount = Stack.StackCount;
	}
}

void FVOneInventoryList::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
{
	for (int32 Index : ChangedIndices)
	{
		FVOneInventoryEntry& Stack = Entries[Index];
		check(Stack.LastObservedCount != INDEX_NONE);
		BroadcastChangeMessage(Stack, /*OldCount=*/ Stack.LastObservedCount, /*NewCount=*/ Stack.StackCount);
		Stack.LastObservedCount = Stack.StackCount;
	}
}

void FVOneInventoryList::BroadcastChangeMessage(FVOneInventoryEntry& Entry, int32 OldCount, int32 NewCount)
{
	FVOneInventoryChangeMessage Message;
	Message.InventoryOwner = OwnerComponent;
	Message.Instance = Entry.Instance;
	Message.NewCount = NewCount;
	Message.Delta = NewCount - OldCount;

	UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(OwnerComponent->GetWorld());
	MessageSystem.BroadcastMessage(TAG_Lyra_Inventory_Message_StackChanged, Message);
}

UVOneInventoryItemInstance* FVOneInventoryList::AddEntry(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount)
{
	UVOneInventoryItemInstance* Result = nullptr;

	check(ItemDef != nullptr);
 	check(OwnerComponent);

	AActor* OwningActor = OwnerComponent->GetOwner();
	check(OwningActor->HasAuthority());


	FVOneInventoryEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.Instance = NewObject<UVOneInventoryItemInstance>(OwnerComponent->GetOwner());  //@TODO: Using the actor instead of component as the outer due to UE-127172
	NewEntry.Instance->SetItemDef(ItemDef);
	for (UVOneInventoryItemFragment* Fragment : GetDefault<UVOneInventoryItemDefinition>(ItemDef)->Fragments)
	{
		if (Fragment != nullptr)
		{
			Fragment->OnInstanceCreated(NewEntry.Instance);
		}
	}
	NewEntry.StackCount = StackCount;
	Result = NewEntry.Instance;

	//const UVOneInventoryItemDefinition* ItemCDO = GetDefault<UVOneInventoryItemDefinition>(ItemDef);
	MarkItemDirty(NewEntry);

	return Result;
}

void FVOneInventoryList::AddEntry(UVOneInventoryItemInstance* Instance)
{
	unimplemented();
}

void FVOneInventoryList::RemoveEntry(UVOneInventoryItemInstance* Instance)
{
	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FVOneInventoryEntry& Entry = *EntryIt;
		if (Entry.Instance == Instance)
		{
			EntryIt.RemoveCurrent();
			MarkArrayDirty();
		}
	}
}

TArray<UVOneInventoryItemInstance*> FVOneInventoryList::GetAllItems() const
{
	TArray<UVOneInventoryItemInstance*> Results;
	Results.Reserve(Entries.Num());
	for (const FVOneInventoryEntry& Entry : Entries)
	{
		if (Entry.Instance != nullptr) //@TODO: Would prefer to not deal with this here and hide it further?
		{
			Results.Add(Entry.Instance);
		}
	}
	return Results;
}

//////////////////////////////////////////////////////////////////////
// UVOneInventoryManagerComponent


void UVOneInventoryManagerComponent::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, InventoryList);
}

bool UVOneInventoryManagerComponent::CanAddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount)
{
	//@TODO: Add support for stack limit / uniqueness checks / etc...
	return true;
}

UVOneInventoryItemInstance* UVOneInventoryManagerComponent::AddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount)
{
	UVOneInventoryItemInstance* Result = nullptr;
	if (ItemDef != nullptr)
	{
		Result = InventoryList.AddEntry(ItemDef, StackCount);
		
		if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && Result)
		{
			AddReplicatedSubObject(Result);
		}
	}
	return Result;
}

void UVOneInventoryManagerComponent::AddItemInstance(UVOneInventoryItemInstance* ItemInstance)
{
	InventoryList.AddEntry(ItemInstance);
	if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && ItemInstance)
	{
		AddReplicatedSubObject(ItemInstance);
	}
}

void UVOneInventoryManagerComponent::RemoveItemInstance(UVOneInventoryItemInstance* ItemInstance)
{
	InventoryList.RemoveEntry(ItemInstance);

	if (ItemInstance && IsUsingRegisteredSubObjectList())
	{
		RemoveReplicatedSubObject(ItemInstance);
	}
}

TArray<UVOneInventoryItemInstance*> UVOneInventoryManagerComponent::GetAllItems() const
{
	return InventoryList.GetAllItems();
}

UVOneInventoryItemInstance* UVOneInventoryManagerComponent::FindFirstItemStackByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const
{
	for (const FVOneInventoryEntry& Entry : InventoryList.Entries)
	{
		UVOneInventoryItemInstance* Instance = Entry.Instance;

		if (IsValid(Instance))
		{
			if (Instance->GetItemDef() == ItemDef)
			{
				return Instance;
			}
		}
	}

	return nullptr;
}

int32 UVOneInventoryManagerComponent::GetTotalItemCountByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const
{
	int32 TotalCount = 0;
	for (const FVOneInventoryEntry& Entry : InventoryList.Entries)
	{
		UVOneInventoryItemInstance* Instance = Entry.Instance;

		if (IsValid(Instance))
		{
			if (Instance->GetItemDef() == ItemDef)
			{
				++TotalCount;
			}
		}
	}

	return TotalCount;
}

bool UVOneInventoryManagerComponent::ConsumeItemsByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 NumToConsume)
{
	AActor* OwningActor = GetOwner();
	if (!OwningActor || !OwningActor->HasAuthority())
	{
		return false;
	}

	//@TODO: N squared right now as there's no acceleration structure
	int32 TotalConsumed = 0;
	while (TotalConsumed < NumToConsume)
	{
		if (UVOneInventoryItemInstance* Instance = UVOneInventoryManagerComponent::FindFirstItemStackByDefinition(ItemDef))
		{
			InventoryList.RemoveEntry(Instance);
			++TotalConsumed;
		}
		else
		{
			return false;
		}
	}

	return TotalConsumed == NumToConsume;
}

void UVOneInventoryManagerComponent::ReadyForReplication()
{
	Super::ReadyForReplication();

	// Register existing UVOneInventoryItemInstance
	if (IsUsingRegisteredSubObjectList())
	{
		for (const FVOneInventoryEntry& Entry : InventoryList.Entries)
		{
			UVOneInventoryItemInstance* Instance = Entry.Instance;

			if (IsValid(Instance))
			{
				AddReplicatedSubObject(Instance);
			}
		}
	}
}

bool UVOneInventoryManagerComponent::ReplicateSubobjects(UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	bool WroteSomething = Super::ReplicateSubobjects(Channel, Bunch, RepFlags);

	for (FVOneInventoryEntry& Entry : InventoryList.Entries)
	{
		UVOneInventoryItemInstance* Instance = Entry.Instance;

		if (Instance && IsValid(Instance))
		{
			WroteSomething |= Channel->ReplicateSubobject(Instance, *Bunch, *RepFlags);
		}
	}

	return WroteSomething;
}

//////////////////////////////////////////////////////////////////////
//

// UCLASS(Abstract)
// class UVOneInventoryFilter : public UObject
// {
// public:
// 	virtual bool PassesFilter(UVOneInventoryItemInstance* Instance) const { return true; }
// };

// UCLASS()
// class UVOneInventoryFilter_HasTag : public UVOneInventoryFilter
// {
// public:
// 	virtual bool PassesFilter(UVOneInventoryItemInstance* Instance) const { return true; }
// };



