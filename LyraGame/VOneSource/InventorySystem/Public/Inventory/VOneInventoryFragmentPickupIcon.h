// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneInventoryItemDefinition.h"

#include "UObject/ObjectPtr.h"
#include "VOneInventoryFragmentPickupIcon.generated.h"

/**
 * 
 */
UCLASS()
class LYRAGAME_API UVOneInventoryFragmentPickupIcon : public UVOneInventoryItemFragment
{
	GENERATED_BODY()
	
public:
	UVOneInventoryFragmentPickupIcon();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	TObjectPtr<USkeletalMesh> SkeletalMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Appearance)
	FLinearColor PadColor;
};
