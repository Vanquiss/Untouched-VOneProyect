// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VOneSource/CompetenceSystem/OperativeComponent/VOneCompetenceOperation.h"
#include "VOneSource/CompetenceSystem/OperativeComponent/Structs/VOneOperativePachage.h"
#include "VOneOperativeInterface.generated.h"






// This class does not need to be modified.
UINTERFACE(Blueprintable, BlueprintType)
class UVOneOperativeInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */

class LYRAGAME_API IVOneOperativeInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Competence Profile | Requirement Interface")
	void RequestOperation(FVOneOperativePackage OperativePackage);
	virtual void RequestOperation_Implementation(FVOneOperativePackage OperativePackage);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Competence Profile | Requirement Interface")
	void RequestedOperationResult(UVOneCompetenceOperation* OperationResult);
	virtual void RequestedOperationResult_Implementation(UVOneCompetenceOperation* OperationResult);
};
