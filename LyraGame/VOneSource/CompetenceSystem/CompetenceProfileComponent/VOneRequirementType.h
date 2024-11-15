// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneRequirementInterface.h"
#include "UObject/Object.h"
#include "VOneRequirementType.generated.h"

/**
 * 
 */
UCLASS(BlueprintType,Blueprintable,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneRequirementType : public UObject, public IVOneRequirementInterface
{

	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Competence Profile")
	UPrimaryDataAsset* DataAsset;

	//~ Begin IVOneRequirementInterface Interface
	UFUNCTION(BlueprintCallable, Category = "Competence Profile | Requirement Interface")
	virtual void CheckRequirements_Implementation() override;
	//~ End IVOneRequirementInterface Interface
};
