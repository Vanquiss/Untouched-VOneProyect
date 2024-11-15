// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneCompetenceOperation_GetLyraAbilitySystem.h"

#include "Character/LyraPawnExtensionComponent.h"

void UVOneCompetenceOperation_GetLyraAbilitySystem::ExecuteOperation_Implementation(
	FVOneOperativePackage OperativePackage)
{
	Super::ExecuteOperation_Implementation(OperativePackage);

	if(OperativePackage.OperationTarget == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Operation Target is null"));
		return;
	}
	

	UActorComponent* PawnExtn =  OperativePackage.OperationTarget->GetComponentByClass(ULyraPawnExtensionComponent::StaticClass());

	if (PawnExtn)
	{
		ULyraPawnExtensionComponent* LyraPawnExtn = Cast<ULyraPawnExtensionComponent>(PawnExtn);
		if (LyraPawnExtn)
		{
			OperationResult.LyraAbilitySystem = LyraPawnExtn->GetLyraAbilitySystemComponent();
		}
	}

	SendOperationResult(this,OperativePackage);
	
}
