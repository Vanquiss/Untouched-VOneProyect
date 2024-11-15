// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneInteractionCoreComponent.h"
#include "UObject/Interface.h"
#include "VOneInteract.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UVOneInteract : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class LYRAGAME_API IVOneInteract
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void Interaction(FVOneInteractionTypeDefinition InteractionTypeDefinition) = 0 ;
};
