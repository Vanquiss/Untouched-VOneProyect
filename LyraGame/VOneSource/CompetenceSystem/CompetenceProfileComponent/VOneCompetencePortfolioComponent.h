// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AVOneCompetenceProfile.h"
#include "Components/ActorComponent.h"
#include "VOneCompetencePortfolioComponent.generated.h"


UCLASS(BlueprintType,Blueprintable,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCompetencePortfolioComponent : public UActorComponent
{
	GENERATED_BODY()


	
public:
	// Sets default values for this component's properties
	UVOneCompetencePortfolioComponent();


	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadWrite, EditInstanceOnly, Category = "Competence Profile | Competence Tag Collection")
    FGameplayTagContainer CompetenceTagCollection;
    
    UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = "Competence Profile | Competence Collection")
    TArray<TSubclassOf<AVOneCompetenceProfile>> CompetenceClassCollection;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = "Competence Profile | Competence Collection Instances")
	TArray<AVOneCompetenceProfile*> CompetenceInstanceCollection;
	

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	TArray<TSubclassOf<AVOneCompetenceProfile>>  GetCompetenceClassCollection();

	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	void SetCompetences(TArray<TSubclassOf<AVOneCompetenceProfile>> Competences);

	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	void AddCompetence(TSubclassOf<AVOneCompetenceProfile> Competence);

	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	bool HasCompetence(FGameplayTag CompetenceTag);

	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	AVOneCompetenceProfile* GetCompetence(FGameplayTag CompetenceTag);

	

	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	bool IsValidCompetence(TSubclassOf<AVOneCompetenceProfile> Competence);

	
	
};
