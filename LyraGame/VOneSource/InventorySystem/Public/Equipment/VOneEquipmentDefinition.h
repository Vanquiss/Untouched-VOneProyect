// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Templates/SubclassOf.h"
#include "VOneSource/CompetenceSystem/CompetenceProfileComponent/VOneAbilitySet.h"
#include "VOneEquipmentDefinition.generated.h"




class AActor;
class ULyraAbilitySet;
class UVOneEquipmentInstance;

USTRUCT()
struct FVOneEquipmentActorToSpawn
{
	GENERATED_BODY()

	FVOneEquipmentActorToSpawn()
	{}

	UPROPERTY(EditAnywhere, Category=Equipment)
	TSubclassOf<AActor> ActorToSpawn;

	UPROPERTY(EditAnywhere, Category=Equipment)
	FName AttachSocket;

	UPROPERTY(EditAnywhere, Category=Equipment)
	FTransform AttachTransform;
};




/**
 * 
 */
UCLASS()
class LYRAGAME_API UVOneEquipmentDefinition : public UObject
{
	GENERATED_BODY()

public:
	UVOneEquipmentDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// Class to spawn
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TSubclassOf<UVOneEquipmentInstance> InstanceType;

	// Gameplay ability sets to grant when this is equipped
	
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TArray<TObjectPtr<const UVOneAbilitySet>> AbilitySetsToGrant;

	// Actors to spawn on the pawn when this is equipped
	UPROPERTY(EditDefaultsOnly, Category=Equipment)
	TArray<FVOneEquipmentActorToSpawn> ActorsToSpawn;
};
