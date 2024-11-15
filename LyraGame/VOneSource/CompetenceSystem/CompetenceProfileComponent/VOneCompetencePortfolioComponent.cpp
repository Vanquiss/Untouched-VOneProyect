// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneCompetencePortfolioComponent.h"


// Sets default values for this component's properties
UVOneCompetencePortfolioComponent::UVOneCompetencePortfolioComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UVOneCompetencePortfolioComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UVOneCompetencePortfolioComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                      FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

TArray<TSubclassOf<AVOneCompetenceProfile>> UVOneCompetencePortfolioComponent::GetCompetenceClassCollection()
{
	
	return CompetenceClassCollection;
}

void UVOneCompetencePortfolioComponent::SetCompetences(TArray<TSubclassOf<AVOneCompetenceProfile>> Competences)
{
	if(Competences.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Competences Portfolio Component: No Competences To Set"));
		return;
	}

	for (auto Competence : Competences)
	{
		bool ValidCompetence = IsValidCompetence(Competence);
		if(ValidCompetence)
		{
			FGameplayTag NewCompetenceTag = Competence.GetDefaultObject()->CompetenceTag;
			CompetenceTagCollection.AddTag(NewCompetenceTag);
			CompetenceClassCollection.Add(Competence);
		}else
		{
			UE_LOG(LogTemp, Warning, TEXT("Invalid Competence Not Added To Portfolio"));
		}
		
		
		
	}
}

void UVOneCompetencePortfolioComponent::AddCompetence(TSubclassOf<AVOneCompetenceProfile> Competence)
{
	bool ValidCompetence = IsValidCompetence(Competence);
	if(ValidCompetence)
	{
		//Add Class
		FGameplayTag NewCompetenceTag = Competence.GetDefaultObject()->CompetenceTag;
		CompetenceTagCollection.AddTag(NewCompetenceTag);
		CompetenceClassCollection.Add(Competence);

		//Create and Add Instance
		
		AVOneCompetenceProfile* NewCompetenceInstance = GetWorld()->SpawnActor<AVOneCompetenceProfile>(Competence);
		CompetenceInstanceCollection.Add(NewCompetenceInstance);
		
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Competence, Not Adding To Portfolio"));
	}
		
}

bool UVOneCompetencePortfolioComponent::HasCompetence(FGameplayTag CompetenceTag)
{
	
	if(CompetenceTagCollection.HasTag(CompetenceTag))
	{
		return true;
	}

	return false;
}

AVOneCompetenceProfile* UVOneCompetencePortfolioComponent::GetCompetence(FGameplayTag CompetenceTag)
{
	if(!HasCompetence(CompetenceTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("Competences Portfolio Component: Competence %s Not Found"), *CompetenceTag.ToString());
		return nullptr;
	}

	for (int i = 0;i<=CompetenceInstanceCollection.Num();i++)
	{
		if(CompetenceInstanceCollection[i]->CompetenceTag == CompetenceTag)
		{
			return CompetenceInstanceCollection[i];
		}
	}
	return nullptr;
	
	
	
}

bool UVOneCompetencePortfolioComponent::IsValidCompetence(TSubclassOf<AVOneCompetenceProfile> Competence)
{

	if(Competence == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Competences Portfolio Component: No Competences To Set"));
		return false;
	}
	
	FGameplayTag NewCompetenceTag = Competence.GetDefaultObject()->CompetenceTag;
	
	if(!NewCompetenceTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Competences Portfolio Component: Competence %s Not Valid Tag"), *Competence->GetName());
		return false;
	}

	//Check if we already have this competence.
	if(CompetenceTagCollection.HasTag(NewCompetenceTag))
	{
		UE_LOG(LogTemp, Warning, TEXT("Competences Portfolio Component: Competence %s Already Exists"), *Competence->GetName());
		return false;
	}


	//@TODO:We should verify requirements from competences before add them to collection.

	return true;
		
}

