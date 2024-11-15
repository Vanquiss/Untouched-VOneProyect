// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneCompetenceOperativePanel.h"


UVOneCompetenceOperativePanel::UVOneCompetenceOperativePanel()
{
}

TMap<EVOneOperationTypeEnum, TSubclassOf<UVOneCompetenceOperation>> UVOneCompetenceOperativePanel::GetOperationsMap()
{
	return OperationsMap;
}

void UVOneCompetenceOperativePanel::SetOperationsMap(
	TMap<EVOneOperationTypeEnum, TSubclassOf<UVOneCompetenceOperation>> NewOperationsMap)
{
	if(NewOperationsMap.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("New Operations Map is empty"));
		return;
	}
	
	OperationsMap = NewOperationsMap;
}

void UVOneCompetenceOperativePanel::ExecuteOperation(EVOneOperationTypeEnum OperationType,FVOneOperativePackage OperativePackage)
{

	if (!OperationsMap.Contains(OperationType))
	{
		UE_LOG(LogTemp, Warning, TEXT("Operation Type not found"));
		return;
	}
	
	
	
	UVOneCompetenceOperation* Operation = NewObject<UVOneCompetenceOperation>(this, OperationsMap[OperationType]);
	if (Operation)
	{
		IVOneOperationInterface* OperationInterface = Cast<IVOneOperationInterface>(Operation);
		if (OperationInterface)
		{
			OperationInterface->ExecuteOperation_Implementation(OperativePackage);
			
		}
	}
	
}

void UVOneCompetenceOperativePanel::RequestOperation_Implementation(FVOneOperativePackage OperativePackage)
{
	IVOneOperativeInterface::RequestOperation_Implementation(OperativePackage);

	ExecuteOperation(OperativePackage.OperationType,OperativePackage);
	
}
