// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/LyraAbilitySystemComponent.h"
#include "VOneSource/CompetenceSystem/OperativeComponent/VOneCompetenceOperation.h"
#include "VOneCompetenceOperation_GetLyraAbilitySystem.generated.h"




USTRUCT(BlueprintType)
struct FVOneOperationResult_GetLyraAbilitySystem
{
	GENERATED_BODY()

public:
	
	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	EVOneOperationTypeEnum OperationType;

	UPROPERTY(BlueprintReadOnly,EditAnywhere)
	ULyraAbilitySystemComponent* LyraAbilitySystem;
	
};

/**
 * 
 */
UCLASS(BlueprintType,Blueprintable,ClassGroup = (Competence), meta = (BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCompetenceOperation_GetLyraAbilitySystem : public UVOneCompetenceOperation
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Operation Result")
	FVOneOperationResult_GetLyraAbilitySystem OperationResult;

	//~ Begin IVOneOperationInterface Interface
	virtual void ExecuteOperation_Implementation(FVOneOperativePackage OperativePackage) override;
	//~ End IVOneOperationInterface Interface

};
