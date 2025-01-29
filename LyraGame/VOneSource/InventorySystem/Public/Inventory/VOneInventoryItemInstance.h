// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"

#include "System/GameplayTagStack.h"
#include "Templates/SubclassOf.h"
#include "VOneInventoryItemInstance.generated.h"

class FLifetimeProperty;
class UVOneInventoryItemDefinition;
class UVOneInventoryItemFragment;

struct FFrame;
struct FGameplayTag;

/**
 * 
 */
UCLASS(BlueprintType)
class LYRAGAME_API UVOneInventoryItemInstance : public UObject
{
	GENERATED_BODY()
public:
	UVOneInventoryItemInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UObject interface
	virtual bool IsSupportedForNetworking() const override { return true; }
	//~End of UObject interface

	// Adds a specified number of stacks to the tag (does nothing if StackCount is below 1)
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void AddStatTagStack(FGameplayTag Tag, int32 StackCount);

	// Removes a specified number of stacks from the tag (does nothing if StackCount is below 1)
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category= Inventory)
	void RemoveStatTagStack(FGameplayTag Tag, int32 StackCount);

	// Returns the stack count of the specified tag (or 0 if the tag is not present)
	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 GetStatTagStackCount(FGameplayTag Tag) const;

	// Returns true if there is at least one stack of the specified tag
	UFUNCTION(BlueprintCallable, Category=Inventory)
	bool HasStatTag(FGameplayTag Tag) const;

	TSubclassOf<UVOneInventoryItemDefinition> GetItemDef() const
	{
		return ItemDef;
	}

	UFUNCTION(BlueprintCallable, BlueprintPure=false, meta=(DeterminesOutputType=FragmentClass))
	const UVOneInventoryItemFragment* FindFragmentByClass(TSubclassOf<UVOneInventoryItemFragment> FragmentClass) const;

	template <typename ResultClass>
	const ResultClass* FindFragmentByClass() const
	{
		return (ResultClass*)FindFragmentByClass(ResultClass::StaticClass());
	}


	//A instance only storage 1 stack, if stack is full, a new instance of the same item def should be created, then ItemDef Defines
	//how many Stacks can exist of the same item instance.
	//When we add a new Item Def, we asign the item def MaxStackSize to this variable.
	UPROPERTY(BlueprintReadWrite, Category=Inventory)
	int32 MaxStackSize;

	UPROPERTY(BlueprintReadWrite, Category=Inventory)
	int32 CurrentStackSize;

	
	UFUNCTION(BlueprintCallable, Category=Inventory)
	bool IsStackFull(){if (CurrentStackSize == MaxStackSize) return true; return false;};

	//Add a stack to the current stack, if the stack is full, return the remainder
	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 AddStackToCurrentStack(int32 StackToAdd);

	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 SubstrackStackToCurrentStack(int32 StackToSubstrack);

private:
#if UE_WITH_IRIS
	/** Register all replication fragments */
	virtual void RegisterReplicationFragments(UE::Net::FFragmentRegistrationContext& Context, UE::Net::EFragmentRegistrationFlags RegistrationFlags) override;
#endif // UE_WITH_IRIS

	void SetItemDef(TSubclassOf<UVOneInventoryItemDefinition> InDef);

	friend struct FVOneInventoryList;

private:
	UPROPERTY(Replicated)
	FGameplayTagStackContainer StatTags;

public:
	// The item definition
	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	FString ItemType;
	
	UPROPERTY(Replicated, BlueprintReadOnly, Category=Inventory)
	TSubclassOf<UVOneInventoryItemDefinition> ItemDef;
};
