// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneInventoryItemDefinition.h"

#include "GameplayTagContainer.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"

#include "VOneInventoryFragmentSetStats.generated.h"


class UVOneInventoryItemInstance;
class UObject;
struct FGameplayTag;



/**
 * 
 */
UCLASS()
class LYRAGAME_API UVOneInventoryFragmentSetStats : public UVOneInventoryItemFragment
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TMap<FGameplayTag, int32> InitialItemStats;

public:
	virtual void OnInstanceCreated(UVOneInventoryItemInstance* Instance) const override;

	int32 GetItemStatByTag(FGameplayTag Tag) const;
};
