// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneInventoryItemDefinition.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "Styling/SlateBrush.h"
#include "VOneInventoryFragmentQuickBarIcon.generated.h"

/**
 * 
 */
UCLASS()
class LYRAGAME_API UVOneInventoryFragmentQuickBarIcon : public UVOneInventoryItemFragment
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	FSlateBrush Brush;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	FSlateBrush AmmoBrush;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	FText DisplayNameWhenEquipped;
};

