// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "VOneInventoryFragment_Operations.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EVOneItemOperations : uint8
{
	None UMETA(DisplayName = "None"),
	Equip_Item UMETA(DisplayName = "Equip Item"),
	Drop_Item UMETA(DisplayName = "Drop Item"),
	Destroy_Item UMETA(DisplayName = "Destroy Item"),
	Move_Item UMETA(DisplayName = "Move Item"),
	Grab_Item UMETA(DisplayName = "Grab Item"),
	Combine_Item UMETA(DisplayName = "Combine Item")
};


UCLASS()
class LYRAGAME_API UVOneInventoryFragment_Operations : public UVOneInventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly,EditAnywhere, Category=VOne)
	TMap<FGameplayTag,EVOneItemOperations> OperationsList;
};
