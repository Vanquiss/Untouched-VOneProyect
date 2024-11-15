#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/NoExportTypes.h"
#include "VOneOperativePachage.generated.h"

UENUM(BlueprintType)
enum class EVOneOperationTypeEnum : uint8
{
	None UMETA(DisplayName = "None"),
	SelectCompetence UMETA(DisplayName = "Select Competence"),
	GetLyraAbilitySystem UMETA(DisplayName = "Get Lyra Ability System"),
	GrantAbility UMETA(DisplayName = "Grant Ability"),
	RemoveAbility UMETA(DisplayName = "Remove Ability"),
	GroupCompetence UMETA(DisplayName = "Group Competence"),
	FilterCompetence UMETA(DisplayName = "Filter Competence"),
	SearchCompetence UMETA(DisplayName = "Search Competence"),
	DisplayCompetence UMETA(DisplayName = "Display Competence"),
	DisplayCompetenceProfile UMETA(DisplayName = "Display Competence Profile"),
};

USTRUCT(BlueprintType)
struct FVOneOperativePackage
{
	GENERATED_BODY()

public:
	//Sending
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Operative Package")
	EVOneOperationTypeEnum OperationType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Operative Package")
	AActor* OperationInstigator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Operative Package")
	AActor* OperationTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Operative Package")
	FGameplayTag Tag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Operative Package")
	bool ListenOperationResultFromMessageChannel;

	


	
	
};



