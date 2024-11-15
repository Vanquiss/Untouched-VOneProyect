// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneCompetenceOperation.h"
#include "PackageManager/VOneOperativeInterface.h"
#include "Structs/VOneOperativePachage.h"

#include "UObject/Object.h"

#include "VOneCompetenceOperativePanel.generated.h"

/**
 * 
 */











UENUM(BlueprintType)
enum class EVOneFilterTypeEnum : uint8
{
	AttributesRequired UMETA(DisplayName = "Attributes Required"),
	CompetencesRequired UMETA(DisplayName = "Competences Required"),
	ProfessionRequired UMETA(DisplayName = "Profession Required"),
};

UCLASS(BlueprintType, Blueprintable, ClassGroup = (VOne), meta = (BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCompetenceOperativePanel : public UObject, public IVOneOperativeInterface
{
	GENERATED_BODY()

protected:
	UPROPERTY(BlueprintType,EditDefaultsOnly, Category = "Competence Operation")
	TMap<EVOneOperationTypeEnum,TSubclassOf<UVOneCompetenceOperation>> OperationsMap;
	

public:
	UVOneCompetenceOperativePanel();

	UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	TMap<EVOneOperationTypeEnum,TSubclassOf<UVOneCompetenceOperation>> GetOperationsMap();

	UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	void SetOperationsMap(TMap<EVOneOperationTypeEnum,TSubclassOf<UVOneCompetenceOperation>> NewOperationsMap);
	
	
	UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	void ExecuteOperation(EVOneOperationTypeEnum OperationType,FVOneOperativePackage OperativePackage);



	//OperativePackageManager will call this method to request a operation 
	UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	virtual void RequestOperation_Implementation(FVOneOperativePackage OperativePackage) override;

	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void OperationResult(EVOneOperationTypeEnum OperationType);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void AddOperation(EVOneOperationTypeEnum OperationType, TSubclassOf<UVOneCompetenceOperation> Operation);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void RemoveOperation(EVOneOperationTypeEnum OperationType);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// TSubclassOf<UVOneCompetenceOperation> GetOperation(EVOneOperationTypeEnum OperationType);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// bool HasOperation(EVOneOperationTypeEnum OperationType);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void ClearOperations();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void SelectCompetence();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void GroupCompetence();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void FilterCompetence();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void SearchCompetence();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void DisplayCompetence();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void DisplayCompetenceProfile();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void AddCompetence(TSubclassOf<AVOneCompetenceProfile> Competence);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void RemoveCompetence(TSubclassOf<AVOneCompetenceProfile> Competence);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void SetCompetences(TArray<TSubclassOf<AVOneCompetenceProfile>> Competences);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// TArray<TSubclassOf<AVOneCompetenceProfile>> GetCompetences();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void SetFilterType(EVOneFilterTypeEnum FilterType);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// EVOneFilterTypeEnum GetFilterType();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void SetFilterValue(FGameplayTag FilterValue);
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// FGameplayTag GetFilterValue();
	//
	// UFUNCTION(BlueprintCallable, Category = "Competence Operation")
	// void SetProfession(FGameplayTag Profession);

	
};
