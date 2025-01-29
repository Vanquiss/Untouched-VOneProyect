// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneSource/InventorySystem/Public/Equipment/VOneEquipmentDefinition.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "Templates/SubclassOf.h"

#include "VOneInventoryFragmentEquippableItem.generated.h"

class UVOneEquipmentDefinition;
class UObject;

/**
 * 
 */
UCLASS()
class LYRAGAME_API UVOneInventoryFragmentEquippableItem : public UVOneInventoryItemFragment
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Blueprintable,EditAnywhere, Category=VOne)
	TSubclassOf<UVOneEquipmentDefinition> EquipmentDefinition;
};
