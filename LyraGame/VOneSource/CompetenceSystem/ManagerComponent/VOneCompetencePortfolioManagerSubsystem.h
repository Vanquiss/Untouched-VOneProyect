// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VOneSource/CompetenceSystem/CompetenceProfileComponent/VOneCompetencePortfolioComponent.h"
#include "VOneCompetencePortfolioManagerSubsystem.generated.h"

UCLASS()
class LYRAGAME_API UVOneCompetencePortfolioManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

public:
	// Sets default values for this actor's properties

	static UVOneCompetencePortfolioManagerSubsystem& Get(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable)
	UVOneCompetencePortfolioComponent* GetCompetencePortfolioComponentFromActor(AActor* Actor);

	UFUNCTION(BlueprintCallable)
	AVOneCompetenceProfile* GetCompetenceProfileFromPortfolio(FGameplayTag InCompetenceTag, UVOneCompetencePortfolioComponent* InPortfolio);

public:

};
