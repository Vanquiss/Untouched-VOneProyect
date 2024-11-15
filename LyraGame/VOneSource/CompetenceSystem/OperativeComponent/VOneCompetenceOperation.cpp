// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneCompetenceOperation.h"

#include "PackageManager/UVOneOperativeManagerSubsystem.h"

UVOneCompetenceOperation::UVOneCompetenceOperation()
{
	
}

void UVOneCompetenceOperation::ExecuteOperation_Implementation(FVOneOperativePackage OperativePackage)
{
}

void UVOneCompetenceOperation::OperationResult_Implementation()
{
	
}


void UVOneCompetenceOperation::SendOperationResult(UVOneCompetenceOperation* OperationResult, FVOneOperativePackage OperativePackage)
{
	//Sends Back de Result of the Operation to PackageManager

	//we asign Sending Package to instance/child of the Operation so we get info from instigator and operation executed.
	OperativePackageFromOperation = OperativePackage;
	
	UVOneOperativeManagerSubsystem& PackageManager = UVOneOperativeManagerSubsystem::Get(this);
	PackageManager.ProcessOperationResult(OperationResult, OperativePackage);
	
}

