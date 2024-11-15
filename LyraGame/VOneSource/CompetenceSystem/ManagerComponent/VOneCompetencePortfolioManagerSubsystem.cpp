// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneCompetencePortfolioManagerSubsystem.h"


void UVOneCompetencePortfolioManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
}

UVOneCompetencePortfolioManagerSubsystem& UVOneCompetencePortfolioManagerSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UVOneCompetencePortfolioManagerSubsystem* Router = UGameInstance::GetSubsystem<UVOneCompetencePortfolioManagerSubsystem>(World->GetGameInstance());
	check(Router);
	return *Router;
}

UVOneCompetencePortfolioComponent* UVOneCompetencePortfolioManagerSubsystem::
GetCompetencePortfolioComponentFromActor(AActor* Actor)
{
	if ((Actor == nullptr))
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor is null in CompetencePortfolioManagerSubsystem::GetCompetencePortfolioComponentFromActor"));
		return nullptr;
	}

	UVOneCompetencePortfolioComponent* CompetencePortfolioComponent = Cast<UVOneCompetencePortfolioComponent>(Actor->GetComponentByClass(UVOneCompetencePortfolioComponent::StaticClass()));
	if (CompetencePortfolioComponent == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor does not have a CompetencePortfolioComponent in CompetencePortfolioManagerSubsystem::GetCompetencePortfolioComponentFromActor"));
		return nullptr;
	}

	return CompetencePortfolioComponent;
}

AVOneCompetenceProfile* UVOneCompetencePortfolioManagerSubsystem::GetCompetenceProfileFromPortfolio(
	FGameplayTag InCompetenceTag, UVOneCompetencePortfolioComponent* InPortfolio)
{
	
	AVOneCompetenceProfile* CompetenceProfile = InPortfolio->GetCompetence(InCompetenceTag);
	if (CompetenceProfile == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("CompetenceProfile is null in CompetencePortfolioManagerSubsystem::GetCompetenceProfileFromPortfolio"));
		return nullptr;
	}

	return CompetenceProfile;
}

