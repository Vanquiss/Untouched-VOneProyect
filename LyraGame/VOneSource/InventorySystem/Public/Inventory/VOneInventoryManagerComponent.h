// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "VOneInventoryManagerComponent.generated.h"




class UVOneInventoryItemDefinition;
class UVOneInventoryItemInstance;
class UVOneInventoryManagerComponent;
class UObject;
struct FFrame;
struct FVOneInventoryList;
struct FNetDeltaSerializeInfo;
struct FReplicationFlags; 

/** A message when an item is added to the inventory */
USTRUCT(BlueprintType,Blueprintable)
struct FVOneInventoryChangeMessage
{
	GENERATED_BODY()

	//@TODO: Tag based names+owning actors for inventories instead of directly exposing the component?
	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	TObjectPtr<UActorComponent> InventoryOwner = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = Inventory)
	TObjectPtr<UVOneInventoryItemInstance> Instance = nullptr;

	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	int32 NewCount = 0;

	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	int32 Delta = 0;
};

/** A single entry in an inventory */


USTRUCT(BlueprintType,Blueprintable)
struct FVOneInventorySlotMessage
{
	GENERATED_BODY()

private:
	friend FVOneInventoryList;
	friend UVOneInventoryManagerComponent;

public:
	UPROPERTY(BlueprintReadWrite,Blueprintable, Category=Inventory)
	UVOneInventoryItemInstance* ItemInstance = nullptr;
	
	UPROPERTY(BlueprintReadWrite,Blueprintable, Category=Inventory)
	AActor* Owner = nullptr;
	
	UPROPERTY(BlueprintReadWrite,Blueprintable, Category=Inventory)
	int32 Slot_ID;
	
};

	


USTRUCT(BlueprintType)
struct FVOneInventoryEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()

	FVOneInventoryEntry()
	{}

	FString GetDebugString() const;

private:
	friend FVOneInventoryList;
	friend UVOneInventoryManagerComponent;

	UPROPERTY()
	TObjectPtr<UVOneInventoryItemInstance> Instance = nullptr;

	UPROPERTY()
	int32 StackCount = 0;

	UPROPERTY(NotReplicated)
	int32 LastObservedCount = INDEX_NONE;
};

/** List of inventory items */
USTRUCT(BlueprintType)
struct FVOneInventoryList : public FFastArraySerializer
{
	GENERATED_BODY()

	FVOneInventoryList()
		: OwnerComponent(nullptr)
	{
	}

	FVOneInventoryList(UActorComponent* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}

	TArray<UVOneInventoryItemInstance*> GetAllItems() const;

	int32 CountAllItems();

public:
	//~FFastArraySerializer contract
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FVOneInventoryEntry, FVOneInventoryList>(Entries, DeltaParms, *this);
	}

	UVOneInventoryItemInstance*  GetInstanceFromSlotID(int32 InSlotID);
	int32 GetSlotIDFromInstance(UVOneInventoryItemInstance* InInstance) const;

	UVOneInventoryItemInstance* AddEntry(TSubclassOf<UVOneInventoryItemDefinition> ItemClass, int32 StackCount);
	void AddEntry(UVOneInventoryItemInstance* Instance);

	void RemoveEntry(UVOneInventoryItemInstance* Instance);

private:
	void BroadcastChangeMessage(FVOneInventoryEntry& Entry, int32 OldCount, int32 NewCount);
	void BroadcastSlotChangedMessage(FGameplayTag ChannelTag,FVOneInventorySlotMessage OutgoingMessage);

private:
	friend UVOneInventoryManagerComponent;

private:
	// Replicated list of items
	UPROPERTY()
	TArray<FVOneInventoryEntry> Entries;

	UPROPERTY()
	TMap<int32,UVOneInventoryItemInstance*> SlotsToInstanceMap;
	
	UPROPERTY()
	int32 SlotID = -1;


	//Size by Slots amount
	UPROPERTY()
	int32 InventorySize = 20;


	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComponent;
};

template<>
struct TStructOpsTypeTraits<FVOneInventoryList> : public TStructOpsTypeTraitsBase2<FVOneInventoryList>
{
	enum { WithNetDeltaSerializer = true };
};







UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneInventoryManagerComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	// Sets default values for this component's properties
	UVOneInventoryManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;



public:

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool CanAddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool CanAddStackToInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, Category=Inventory)
	void SetInventorySize(int32 NewSize);

	UFUNCTION(BlueprintCallable, BlueprintPure,Category=Inventory)
	int32 GetInventorySize();
	
	UFUNCTION(BlueprintCallable,BlueprintPure, Category=Inventory)
	int32 GetCurrentSlotID();

	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 GetInventorySlotIDFromInstance(UVOneInventoryItemInstance* InInstance) const;

	UFUNCTION(BlueprintCallable, Category=Inventory)
	UVOneInventoryItemInstance* GetInventoryItemFromSlotID(int32 SlotID);

	UFUNCTION(BlueprintCallable, Category=Inventory)
	void SendNewSlotMessage(FGameplayTag ChannelTag,FVOneInventorySlotMessage OutgoingMessage);
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	UVOneInventoryItemInstance* AddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void AddStackItemInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount);
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	int32 SubstraclStackItemInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount);

	UFUNCTION()
	void OnRep_InventorySlot(UVOneInventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool RemoveItemInstance(UVOneInventoryItemInstance* ItemInstance, int32 StackCount);

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	TArray<UVOneInventoryItemInstance*> GetAllItems() const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	UVOneInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	int32 GetTotalItemFullStacksByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	int32 GetTotalItemCountByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const;

	UFUNCTION(BlueprintCallable, Category=Inventory)
	bool ConsumeItemsByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 NumToConsume);

	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 GetItemsNum();

	
	//~UObject interface
	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;
	virtual void ReadyForReplication() override;
	//~End of UObject interface

private:
	UPROPERTY()
	FVOneInventoryList InventoryList;
           
};




































