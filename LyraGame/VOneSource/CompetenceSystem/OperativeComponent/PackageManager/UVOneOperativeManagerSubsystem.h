// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneOperativeInterface.h"
#include "UObject/Object.h"
#include "GameFramework/GameplayMessageSubsystem.h"

#include "VOneSource/CompetenceSystem/OperativeComponent/Structs/VOneOperativePachage.h"
#include "VOneSource/CompetenceSystem/OperativeComponent/VOneCompetenceOperativePanel.h"

#include "UVOneOperativeManagerSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FVOneOperativePackageResult
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly,EditAnywhere)
	UVOneCompetenceOperation* OperationResult;
	
};




/**
 * 
 */
UCLASS(Blueprintable,BlueprintType, ClassGroup = (VOne), meta = (BlueprintSpawnableComponent))
class LYRAGAME_API UVOneOperativeManagerSubsystem : public UGameInstanceSubsystem, public IVOneOperativeInterface
{
	GENERATED_BODY()

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

protected:
	UPROPERTY(Blueprintable,BlueprintType, EditAnywhere, Category = "Operative Panel")
	UVOneCompetenceOperativePanel* OperativePanel;

public:

	/* @return the message router for the game instance associated with the world of the specified object
	*/
	static UVOneOperativeManagerSubsystem& Get(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable)
	void SetOperativePanel(UVOneCompetenceOperativePanel* InOperativePanel);

	UFUNCTION(BlueprintCallable,BlueprintPure)
	UVOneCompetenceOperativePanel* GetOperativePanel( );


	// Callback para manejar los mensajes recibidos
	UFUNCTION(BlueprintCallable)
	void OnOperationRequestedCallback(FGameplayTag InChannel, const FVOneOperativePackage&  InMessage);

	//Called in Operation Instance when a operation ends its process and sends back results
	UFUNCTION(BlueprintCallable)
	void ProcessOperationResult(UVOneCompetenceOperation* OperationResult, FVOneOperativePackage OperativePackage);

	UFUNCTION(BlueprintCallable)
	void BroadcastToSubmitter(UVOneCompetenceOperation* OperationResult);
	
	
	//For Referencing 
	// AVOneOperativePackageManager* PackageManager = AVOneOperativePackageManager::GetInstance();
	
};
