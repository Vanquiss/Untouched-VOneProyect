// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Object.h"
#include "VOneActionType.generated.h"

USTRUCT(BlueprintType)
struct FVOneActionContextData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FString Message;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	int32 OtherNumber;;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	float OtherParameter;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	bool bOtherBool;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FGameplayTag OtherTag;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FGameplayTagContainer OtherTags;
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* OtherActor;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TArray<AActor*> OthersActors;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	USoundBase* OtherSound;

	


	
	
};


USTRUCT(BlueprintType)
struct FVOneActionContext
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* InstigatorOwnerComponent;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* TargetOwnerComponent;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FVOneActionContextData ContextData;
	
};


/**
 * 
 */
UCLASS(BlueprintType,Blueprintable)
class LYRAGAME_API AVOneActionType : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly,  Category = Interaction)
	FName ActionName;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FString ActionDescription;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FString ActionIcon;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FVOneActionContext ThisActionContext;


	//This Funtion should be overried by child classes and implement the action logic, since only this method will be called
	//by the Interaction System.
	UFUNCTION(BlueprintNativeEvent, Category = "Interaction")
	void ExecuteAction(FVOneActionContext ActionContext);
	virtual void ExecuteAction_Implementation(FVOneActionContext ActionContext);
};
