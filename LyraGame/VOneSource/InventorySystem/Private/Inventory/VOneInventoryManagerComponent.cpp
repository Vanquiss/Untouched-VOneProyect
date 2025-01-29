// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryManagerComponent.h"

#include "AITestsCommon.h"
#include "AITestsCommon.h"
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

UVOneInventoryItemInstance* FVOneInventoryList::GetInstanceFromSlotID(int32 InSlotID)
{
	
	return SlotsToInstanceMap.FindRef(InSlotID);
}

int32 FVOneInventoryList::GetSlotIDFromInstance(UVOneInventoryItemInstance* InInstance) const
{
	const int32* InSlotID = SlotsToInstanceMap.FindKey(InInstance);
	return InSlotID ? *InSlotID : INDEX_NONE;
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

void FVOneInventoryList::BroadcastSlotChangedMessage(FGameplayTag ChannelTag, FVOneInventorySlotMessage OutgoingMessage)
{
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(OwnerComponent->GetWorld());


	MessageSubsystem.BroadcastMessage(ChannelTag, OutgoingMessage);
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
	NewEntry.Instance->MaxStackSize = GetDefault<UVOneInventoryItemDefinition>(ItemDef)->MaxStackSize;
	
	//Asig slot id to each entire, so each instance(stack) of a item has a unique slot id
	
	if(SlotID + 1 > InventorySize)
	{
		return nullptr;
	}
	
	SlotID += 1;
	SlotsToInstanceMap.Add(SlotID, NewEntry.Instance);
	ItemDef->GetDefaultObject<UVOneInventoryItemDefinition>()->LastAddedInstance = NewEntry.Instance;
	
	for (UVOneInventoryItemFragment* Fragment : GetDefault<UVOneInventoryItemDefinition>(ItemDef)->Fragments)
	{
		if (Fragment != nullptr)
		{
			Fragment->OnInstanceCreated(NewEntry.Instance);
		}
	}
	
	//NewEntry.StackCount = NewEntry.StackCount + StackCount;
	//NewEntry.StackCount = StackCount;
	Result = NewEntry.Instance;


	//Send to UI the new slot
	FVOneInventorySlotMessage SlotMessage;
	SlotMessage.Owner = OwnerComponent->GetOwner();
	SlotMessage.ItemInstance = Result;
	SlotMessage.Slot_ID = GetSlotIDFromInstance(Result);
	UGameplayTagsManager& TagManager = UGameplayTagsManager::Get();
	FGameplayTag Tag = TagManager.RequestGameplayTag(FName("AVOneInventorySystem.UIMessage.CreateSlot"));
	FGameplayTag Tag2 = TagManager.RequestGameplayTag(FName("AVOneInventorySystem.UIMessage.UpdateInventorySlot"));
	BroadcastSlotChangedMessage( Tag,SlotMessage);
	BroadcastSlotChangedMessage( Tag2,SlotMessage);
	
	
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
		
			
			if(SlotID - 1 < 0)
			{
				return;
			}
			
			
			SlotsToInstanceMap.Remove(GetSlotIDFromInstance(Instance));
			///We must remove the last added instance of the item def
			Instance->GetItemDef()->GetDefaultObject<UVOneInventoryItemDefinition>()->LastAddedInstance = nullptr;
			Instance = nullptr;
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

int32 FVOneInventoryList::CountAllItems()
{
	return Entries.Num();
}

//////////////////////////////////////////////////////////////////////
// UVOneInventoryManagerComponent

//
// void UVOneInventoryManagerComponent::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
//
// 	DOREPLIFETIME(ThisClass, InventoryList);
// }

bool UVOneInventoryManagerComponent::CanAddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount)
{
	//@TODO: Add support for stack limit / uniqueness checks / etc...

	UVOneInventoryItemInstance* Result = nullptr;
	if (ItemDef == nullptr)
	{
		return false;
	}


	
	return true;
}

bool UVOneInventoryManagerComponent::CanAddStackToInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount)
{
		
	//If ItemDef already exists in the inventory, we must chek if:
	
	
	if(ItemInstance != nullptr)
	{
		
		int32 TempStackSize = ItemInstance->CurrentStackSize;

		if(TempStackSize + StackCount > ItemInstance->MaxStackSize)
		{
			return false;
		}else
		{
			return true;
		}
	
	}
	return false;
	
}

void UVOneInventoryManagerComponent::SetInventorySize(int32 NewSize)
{
	InventoryList.InventorySize = NewSize;
}

int32 UVOneInventoryManagerComponent::GetInventorySize()
{
	return InventoryList.InventorySize;
}

int32 UVOneInventoryManagerComponent::GetCurrentSlotID()
{
	return InventoryList.SlotID;
}

int32 UVOneInventoryManagerComponent::GetInventorySlotIDFromInstance(UVOneInventoryItemInstance* InInstance) const
{
	int32 InSlotID = InventoryList.GetSlotIDFromInstance(InInstance);
	return InSlotID;
}

UVOneInventoryItemInstance* UVOneInventoryManagerComponent::GetInventoryItemFromSlotID(int32 InSlotID)
{
	return InventoryList.GetInstanceFromSlotID(InSlotID);
}

void UVOneInventoryManagerComponent::SendNewSlotMessage(FGameplayTag ChannelTag,FVOneInventorySlotMessage OutgoingMessage)
{
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);


	MessageSubsystem.BroadcastMessage(ChannelTag, OutgoingMessage);
	
}

UVOneInventoryItemInstance* UVOneInventoryManagerComponent::AddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount)
{
	UVOneInventoryItemInstance* Result = nullptr;
	if (ItemDef == nullptr)
	{
		return nullptr;
	}
	
	//If ItemDef already exists in the inventory, we must chek if:
	/*
	 * 1.- If the stack is full, we must create a new stack if the item def allows it
	 *
	 */
		
	Result = FindFirstItemStackByDefinition(ItemDef);
	//Check if this item def has been added before
	//Result = ItemDef->GetDefaultObject<UVOneInventoryItemDefinition>()->LastAddedInstance;
	if(Result == nullptr)
	{
		Result = InventoryList.AddEntry(ItemDef, StackCount);
		AddStackItemInstance(Result, StackCount);
		//After adding stack, update the UI with the new values
		OnRep_InventorySlot(Result);
		
		if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && Result)
		{
			AddReplicatedSubObject(Result);
		}
		return Result;
	}
	

	//We must ask for the last stack of the item def to check if its full
	if (Result->IsStackFull())
	{
		//Count how many instances of a item def we have since each instance represents a stack
		int32 FullStacks = GetTotalItemFullStacksByDefinition(ItemDef);

		if(FullStacks == Result->GetItemDef()->GetDefaultObject<UVOneInventoryItemDefinition>()->MaxStacks)
		{
			//We can't create a new stack, we must return the full stack
			
			return nullptr;
		}
		
		//If Current Stack is full, but FullStacks limit has not been reached, we can create a new stack
		Result = InventoryList.AddEntry(ItemDef, StackCount);
		
		AddStackItemInstance(Result, StackCount);
		//After adding stack, update the UI with the new values
		OnRep_InventorySlot(Result);
		
        if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && Result)
        {
            AddReplicatedSubObject(Result);
        	//After adding stack, update the UI with the new values
        	//OnRep_InventorySlot(Result);
        }
	}else
	{
		//If the stack is not full, we can add the stack to the existing stack
		AddStackItemInstance(Result, StackCount);
		//After adding stack, update the UI with the new values
		OnRep_InventorySlot(Result);
	}
	
	return Result;
}

void UVOneInventoryManagerComponent::AddStackItemInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount)
{
	//We add a stack to current stack, most of the time, The stack will be 1, but to move stacks between inventories, we must be able to add more than a stack of 1
	int32 Remainder = ItemInstance->AddStackToCurrentStack(StackCount);
	if(Remainder > 0)
	{
		//If there's a remainder, we must create a new stack with the remainder of the stack until all stacks allowed are full
		UVOneInventoryItemInstance* RecursiveResult = nullptr;
		RecursiveResult = AddItemDefinition(ItemInstance->GetItemDef(), Remainder);
		
		
		
	}
}

int32 UVOneInventoryManagerComponent::SubstraclStackItemInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount)
{
	//We add a stack to current stack, most of the time, The stack will be 1, but to move stacks between inventories, we must be able to add more than a stack of 1
	int32 Remainder = ItemInstance->SubstrackStackToCurrentStack(StackCount);

	//@todo: Implement recursive substraction of stacks, Right now when we try to remove a item instance we pass the same item
	//instance that where just deleted, we should pass the item instance (if exist) that we want to substrack the remainder 
	
	//If remainder < 0, means that we substrack higher amount of the current stack size, so we should check if there is other stacks left to substrack the remainder
	// if(Remainder < 0)
	// {
	// 	//If there's a remainder, we must create a new stack with the remainder of the stack until all stacks allowed are full
	// 	InventoryList.RemoveEntry(ItemInstance);
	// 	RemoveItemInstance(ItemInstance, StackCount);
	// }

	return Remainder;
}

void UVOneInventoryManagerComponent::OnRep_InventorySlot(UVOneInventoryItemInstance* ItemInstance)
{
	//After adding stack, update the UI with the new values
	FVOneInventorySlotMessage SlotMessage;
	SlotMessage.Owner = this->GetOwner();
	SlotMessage.ItemInstance = ItemInstance;
	SlotMessage.Slot_ID = InventoryList.GetSlotIDFromInstance(ItemInstance);
	UGameplayTagsManager& TagManager = UGameplayTagsManager::Get();
	FGameplayTag Tag = TagManager.RequestGameplayTag(FName("AVOneInventorySystem.UIMessage.UpdateInventorySlot"));
	SendNewSlotMessage( Tag,SlotMessage);
}


// void UVOneInventoryManagerComponent::AddItemInstance(UVOneInventoryItemInstance* ItemInstance)
// {
// 	InventoryList.AddEntry(ItemInstance);
// 	if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && ItemInstance)
// 	{
// 		AddReplicatedSubObject(ItemInstance);
// 	}
// }

bool UVOneInventoryManagerComponent::RemoveItemInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount)
{
	//Deleted Instance var is used (or should be) for check if we must destroy slots in UI
	//todo: change it to send the message directly from here 

	bool DeletedInstance = false;
	//InventoryList.RemoveEntry(ItemInstance);
	int32 Remainder = SubstraclStackItemInstance(ItemInstance, StackCount);
	if(Remainder <=  0)
	{
		InventoryList.RemoveEntry(ItemInstance);
		DeletedInstance = true;
		RemoveReplicatedSubObject(ItemInstance);
	}
	
	if (ItemInstance && IsUsingRegisteredSubObjectList())
	{
		RemoveReplicatedSubObject(ItemInstance);
	}

	return DeletedInstance;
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

int32 UVOneInventoryManagerComponent::GetTotalItemFullStacksByDefinition(
	TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const
{
	int32 TotalCount = 0;
	for (const FVOneInventoryEntry& Entry : InventoryList.Entries)
	{
		UVOneInventoryItemInstance* Instance = Entry.Instance;

		if (IsValid(Instance))
		{
			if (Instance->GetItemDef() == ItemDef)
			{
				if(Instance->IsStackFull())
				{
					++TotalCount;
				};
			}
		}
	}

	return TotalCount;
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

int32 UVOneInventoryManagerComponent::GetItemsNum()
{
	return InventoryList.CountAllItems();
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



