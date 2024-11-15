// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneCompetenceOperation_SelectCompetence.h"

#include "VOneSource/CompetenceSystem/ManagerComponent/VOneCompetencePortfolioManagerSubsystem.h"


void UVOneCompetenceOperation_SelectCompetence::ExecuteOperation_Implementation(FVOneOperativePackage OperativePackage)
{
	
	Super::ExecuteOperation_Implementation(OperativePackage);

	UE_LOG(LogTemp, Log, TEXT("SELECT COMPETENCE OPERATION"));

	
	UVOneCompetencePortfolioManagerSubsystem& CompetenceManagerSubsystem = UVOneCompetencePortfolioManagerSubsystem::Get(this);

	UVOneCompetencePortfolioComponent* Portfolio = CompetenceManagerSubsystem.GetCompetencePortfolioComponentFromActor(OperativePackage.OperationTarget);

	if(Portfolio)
	{
		AVOneCompetenceProfile* CompetenceInstance = CompetenceManagerSubsystem.GetCompetenceProfileFromPortfolio(OperativePackage.Tag,Portfolio);

		if(CompetenceInstance)
		{
			OperationResult.CompetenceProfile = CompetenceInstance;
		}
	}

	
	
	SendOperationResult(this,OperativePackage);
	
	
}




