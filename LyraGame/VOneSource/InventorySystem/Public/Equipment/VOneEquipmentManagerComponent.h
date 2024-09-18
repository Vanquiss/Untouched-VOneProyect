// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnComponent.h"
#include "AbilitySystem/LyraAbilitySet.h"
#include "Components/PawnComponent.h"
#include "Net/Serialization/FastArraySerializer.h"

#include "VOneEquipmentManagerComponent.generated.h"



class UActorComponent;
class ULyraAbilitySystemComponent;
class UVOneEquipmentDefinition;
class UVOneEquipmentInstance;
class UVOneEquipmentManagerComponent;
class UObject;
struct FFrame;
struct FVOneEquipmentList;
struct FNetDeltaSerializeInfo;
struct FReplicationFlags;

/** A single piece of applied equipment */
USTRUCT(BlueprintType)
struct FVOneAppliedEquipmentEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()

	FVOneAppliedEquipmentEntry()
	{}

	FString GetDebugString() const;

private:
	friend FVOneEquipmentList;
	friend UVOneEquipmentManagerComponent;

	// The equipment class that got equipped
	UPROPERTY()
	TSubclassOf<UVOneEquipmentDefinition> EquipmentDefinition;

	UPROPERTY()
	TObjectPtr<UVOneEquipmentInstance> Instance = nullptr;

	// Authority-only list of granted handles
	UPROPERTY(NotReplicated)
	FLyraAbilitySet_GrantedHandles GrantedHandles;
};

/** List of applied equipment */
USTRUCT(BlueprintType)
struct FVOneEquipmentList : public FFastArraySerializer
{
	GENERATED_BODY()

	FVOneEquipmentList()
		: OwnerComponent(nullptr)
	{
	}

	FVOneEquipmentList(UActorComponent* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}

public:
	//~FFastArraySerializer contract
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FVOneAppliedEquipmentEntry, FVOneEquipmentList>(Entries, DeltaParms, *this);
	}

	UVOneEquipmentInstance* AddEntry(TSubclassOf<UVOneEquipmentDefinition> EquipmentDefinition);
	void RemoveEntry(UVOneEquipmentInstance* Instance);

private:
	ULyraAbilitySystemComponent* GetAbilitySystemComponent() const;

	friend UVOneEquipmentManagerComponent;

private:
	// Replicated list of equipment entries
	UPROPERTY()
	TArray<FVOneAppliedEquipmentEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComponent;
};

template<>
struct TStructOpsTypeTraits<FVOneEquipmentList> : public TStructOpsTypeTraitsBase2<FVOneEquipmentList>
{
	enum { WithNetDeltaSerializer = true };
};




UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneEquipmentManagerComponent : public UPawnComponent
{
	GENERATED_BODY()

public:
	UVOneEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	UVOneEquipmentInstance* EquipItem(TSubclassOf<UVOneEquipmentDefinition> EquipmentDefinition);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	void UnequipItem(UVOneEquipmentInstance* ItemInstance);

	//~UObject interface
	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;
	//~End of UObject interface

	//~UActorComponent interface
	//virtual void EndPlay() override;
	virtual void InitializeComponent() override;
	virtual void UninitializeComponent() override;
	virtual void ReadyForReplication() override;
	//~End of UActorComponent interface

	/** Returns the first equipped instance of a given type, or nullptr if none are found */
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UVOneEquipmentInstance* GetFirstInstanceOfType(TSubclassOf<UVOneEquipmentInstance> InstanceType);

	/** Returns all equipped instances of a given type, or an empty array if none are found */
	UFUNCTION(BlueprintCallable, BlueprintPure)
	TArray<UVOneEquipmentInstance*> GetEquipmentInstancesOfType(TSubclassOf<UVOneEquipmentInstance> InstanceType) const;

	template <typename T>
	T* GetFirstInstanceOfType()
	{
		return (T*)GetFirstInstanceOfType(T::StaticClass());
	}

private:
	UPROPERTY(Replicated)
	FVOneEquipmentList EquipmentList;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
