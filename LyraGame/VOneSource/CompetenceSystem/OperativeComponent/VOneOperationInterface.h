// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Structs/VOneOperativePachage.h"
#include "UObject/Interface.h"
#include "VOneOperationInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(Blueprintable)
class UVOneOperationInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class LYRAGAME_API IVOneOperationInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Competence Profile | Requirement Interface")
	void ExecuteOperation(FVOneOperativePackage OperativePackage);
	virtual void ExecuteOperation_Implementation(FVOneOperativePackage OperativePackage) = 0;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Competence Profile | Requirement Interface")
	void OperationResult();
	virtual void OperationResult_Implementation() = 0;
};
