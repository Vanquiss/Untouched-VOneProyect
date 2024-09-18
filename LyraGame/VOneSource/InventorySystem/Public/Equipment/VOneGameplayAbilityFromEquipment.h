// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/LyraGameplayAbility.h"
#include "VOneGameplayAbilityFromEquipment.generated.h"



class UVOneEquipmentInstance;
class UVOneInventoryItemInstance;

/**
 * 
 */
UCLASS()
class LYRAGAME_API UVOneGameplayAbilityFromEquipment : public ULyraGameplayAbility
{
	GENERATED_BODY()
	
public:

	UVOneGameplayAbilityFromEquipment(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category="Lyra|Ability")
	UVOneEquipmentInstance* GetAssociatedEquipment() const;

	UFUNCTION(BlueprintCallable, Category = "Lyra|Ability")
	UVOneInventoryItemInstance* GetAssociatedItem() const;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
};
