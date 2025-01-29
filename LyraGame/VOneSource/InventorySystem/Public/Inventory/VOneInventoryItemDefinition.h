// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VOneInventoryItemDefinition.generated.h"



template <typename T> class TSubclassOf;

class UVOneInventoryItemInstance;
struct FFrame;

//////////////////////////////////////////////////////////////////////

// Represents a fragment of an item definition
UCLASS(DefaultToInstanced, EditInlineNew, Abstract)
class UVOneInventoryItemFragment : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnInstanceCreated(UVOneInventoryItemInstance* Instance) const {}
};



/**
* //////////////////////////////////////////////////////////////////////

/**
 * UVOneInventoryItemDefinition
 */

 
UCLASS(Blueprintable, Const, Abstract)
class LYRAGAME_API UVOneInventoryItemDefinition : public UObject
{
	GENERATED_BODY()
public:
	UVOneInventoryItemDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display)
	FText DisplayName;

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display, Instanced)
	TArray<TObjectPtr<UVOneInventoryItemFragment>> Fragments;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display)
	int32 MaxStacks = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display)
	int32 MaxStackSize = 1;

	UPROPERTY(BlueprintReadWrite,EditInstanceOnly,Blueprintable,Category=Display)
	UVOneInventoryItemInstance* LastAddedInstance = nullptr;
	

public:
	const UVOneInventoryItemFragment* FindFragmentByClass(TSubclassOf<UVOneInventoryItemFragment> FragmentClass) const;
};



//@TODO: Make into a subsystem instead?
UCLASS()
class UVOneInventoryFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	UFUNCTION(BlueprintCallable, meta=(DeterminesOutputType=FragmentClass))
	static const UVOneInventoryItemFragment* FindItemDefinitionFragment(TSubclassOf<UVOneInventoryItemDefinition> ItemDef, TSubclassOf<UVOneInventoryItemFragment> FragmentClass);
};

