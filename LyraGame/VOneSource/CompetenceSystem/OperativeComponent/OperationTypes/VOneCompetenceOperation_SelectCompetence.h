// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneSource/CompetenceSystem/CompetenceProfileComponent/AVOneCompetenceProfile.h"
#include "VOneSource/CompetenceSystem/OperativeComponent/VOneCompetenceOperation.h"
#include "VOneSource/CompetenceSystem/OperativeComponent/Structs/VOneOperativePachage.h"
#include "VOneCompetenceOperation_SelectCompetence.generated.h"



USTRUCT(BlueprintType)
struct FVOneOperationResult_SelectCompetence
{
	GENERATED_BODY()

public:
	
	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	EVOneOperationTypeEnum OperationType;

	UPROPERTY(BlueprintReadOnly,EditAnywhere)
	AVOneCompetenceProfile* CompetenceProfile;
	
};





/**
 * 
 */
UCLASS(BlueprintType, Blueprintable, ClassGroup = (VOne), meta = (BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCompetenceOperation_SelectCompetence : public UVOneCompetenceOperation
{
	GENERATED_BODY()



	
	
public:

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Operation Result")
	FVOneOperationResult_SelectCompetence OperationResult;

	


	//~ Begin IVOneOperationInterface Interface
	virtual void ExecuteOperation_Implementation(FVOneOperativePackage OperativePackage) override;
	//~ End IVOneOperationInterface Interface

	// UFUNCTION()
	// virtual void SendOperationResult() override; 
	
};
