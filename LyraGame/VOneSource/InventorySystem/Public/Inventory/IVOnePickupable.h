// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VOneInventoryManagerComponent.h"
#include "IVOnePickupable.generated.h"




template <typename InterfaceType> class TScriptInterface;

class AActor;
class UVOneInventoryItemDefinition;
class UVOneInventoryItemInstance;
class UVOneInventoryManagerComponent;
class UObject;
struct FFrame;

USTRUCT(BlueprintType)
struct FVOnePickupTemplate
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	int32 StackCount = 1;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UVOneInventoryItemDefinition> ItemDef;
};

USTRUCT(BlueprintType)
struct FVOnePickupInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UVOneInventoryItemInstance> Item = nullptr;
};

USTRUCT(BlueprintType)
struct FVOneInventoryPickup
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FVOnePickupInstance> Instances;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FVOnePickupTemplate> Templates;
};




// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UIVOnePickupable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class LYRAGAME_API IIVOnePickupable
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	virtual FVOneInventoryPickup GetPickupInventory() const = 0;

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
};



/**  */
UCLASS()
class UVOnePickupableStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UVOnePickupableStatics();

public:
	UFUNCTION(BlueprintPure)
	static TScriptInterface<IIVOnePickupable> GetFirstPickupableFromActor(AActor* Actor);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "Ability"))
	static void AddPickupToInventory(UVOneInventoryManagerComponent* InventoryComponent, TScriptInterface<IIVOnePickupable> Pickup);
};
