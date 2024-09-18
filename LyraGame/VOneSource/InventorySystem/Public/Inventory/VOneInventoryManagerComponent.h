// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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
USTRUCT(BlueprintType)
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

	UVOneInventoryItemInstance* AddEntry(TSubclassOf<UVOneInventoryItemDefinition> ItemClass, int32 StackCount);
	void AddEntry(UVOneInventoryItemInstance* Instance);

	void RemoveEntry(UVOneInventoryItemInstance* Instance);

private:
	void BroadcastChangeMessage(FVOneInventoryEntry& Entry, int32 OldCount, int32 NewCount);

private:
	friend UVOneInventoryManagerComponent;

private:
	// Replicated list of items
	UPROPERTY()
	TArray<FVOneInventoryEntry> Entries;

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
	UVOneInventoryItemInstance* AddItemDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void AddItemInstance(UVOneInventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void RemoveItemInstance(UVOneInventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	TArray<UVOneInventoryItemInstance*> GetAllItems() const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	UVOneInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const;

	int32 GetTotalItemCountByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef) const;
	bool ConsumeItemsByDefinition(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, int32 NumToConsume);

	//~UObject interface
	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;
	virtual void ReadyForReplication() override;
	//~End of UObject interface

private:
	UPROPERTY(Replicated)
	FVOneInventoryList InventoryList;
           
};




































