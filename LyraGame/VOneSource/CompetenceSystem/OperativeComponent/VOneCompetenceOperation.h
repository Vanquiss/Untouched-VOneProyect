// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneOperationInterface.h"

#include "UObject/Object.h"
#include "VOneCompetenceOperation.generated.h"


/**
 * 
 */
UCLASS(BlueprintType, Blueprintable, ClassGroup = (VOne), meta = (BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCompetenceOperation : public UObject, public IVOneOperationInterface
{
	GENERATED_BODY()

	

public:
	UVOneCompetenceOperation();

	UPROPERTY(BlueprintReadOnly,EditAnywhere)
	FVOneOperativePackage OperativePackageFromOperation;

	
	//~ Begin IVOneOperationInterface Interface
	virtual void ExecuteOperation_Implementation(FVOneOperativePackage OperativePackage) override;
	virtual void OperationResult_Implementation() override;
	//~ End IVOneOperationInterface Interface


	UFUNCTION()
	virtual void SendOperationResult(UVOneCompetenceOperation* OperationResult, FVOneOperativePackage OperativePackage);
};
