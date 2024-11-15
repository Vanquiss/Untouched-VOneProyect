// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VOneRequirementInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(Blueprintable)
class UVOneRequirementInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class LYRAGAME_API IVOneRequirementInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Competence Profile | Requirement Interface")
	void CheckRequirements();
	virtual void CheckRequirements_Implementation() = 0;
};
