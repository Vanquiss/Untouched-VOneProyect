// Fill out your copyright notice in the Description page of Project Settings.


#include "UVOneOperativeManagerSubsystem.h"
#include "GameFramework/GameplayMessageSubsystem.h"


void UVOneOperativeManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	FGameplayTag ChannelTag = FGameplayTag::RequestGameplayTag(TEXT("AVOneCompetenceSystem.OperativePackage.Message")); // Correct syntax for FGameplayTag
	FGameplayMessageListenerHandle ListenerHandle = MessageSubsystem.RegisterListener(ChannelTag, this, &UVOneOperativeManagerSubsystem::OnOperationRequestedCallback);
	
}

UVOneOperativeManagerSubsystem& UVOneOperativeManagerSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UVOneOperativeManagerSubsystem* Router = UGameInstance::GetSubsystem<UVOneOperativeManagerSubsystem>(World->GetGameInstance());
	check(Router);
	return *Router;
}

void UVOneOperativeManagerSubsystem::SetOperativePanel(UVOneCompetenceOperativePanel* InOperativePanel)
{
	OperativePanel = InOperativePanel;
}

UVOneCompetenceOperativePanel* UVOneOperativeManagerSubsystem::GetOperativePanel()
{
	
	return OperativePanel;
}


void UVOneOperativeManagerSubsystem::OnOperationRequestedCallback(FGameplayTag InChannel,
                                                                const FVOneOperativePackage& InMessage)
{
	//We received a message requesting a execution of a operation
	//We call Operative Interface->request  operation, passing the operation type enum from message

	
	if (InMessage.OperationType == EVOneOperationTypeEnum::None)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not Operation Type Requested"));
		return;
	}

	
	if (OperativePanel)
	{
		IVOneOperativeInterface* OperationInterface = Cast<IVOneOperativeInterface>(OperativePanel);
		if (OperationInterface)
		{
			OperationInterface->RequestOperation_Implementation(InMessage);
			
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("NO OPERATIVE PANEL FOUND - PACKAGE MANAGER - ON MESSAGE RECEIVED"));
		return;
	}
}

void UVOneOperativeManagerSubsystem::ProcessOperationResult(UVOneCompetenceOperation* OperationResult, FVOneOperativePackage OperativePackage)

{
	//This way we dont need for the instigator to implement the IVOneOperativeInterface, but result its sended to all listenres.
	//Todo:Code a filter for this
	
	
	if(OperativePackage.ListenOperationResultFromMessageChannel)
	{
		BroadcastToSubmitter(OperationResult);
		return;
	}

	if(OperativePackage.OperationInstigator == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("NO OPERATION INSTIGATOR FOUND - PACKAGE MANAGER - PROCESS OPERATION RESULT"));
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("INSTIGATOR: %s"), *OperationResult->OperativePackageFromOperation.OperationInstigator->GetClass()->GetName());
	
	//send result to the instigator
	if(IVOneOperativeInterface* OperationInterface = Cast<IVOneOperativeInterface>(OperationResult->OperativePackageFromOperation.OperationInstigator))
	{
		OperationInterface->RequestedOperationResult_Implementation(OperationResult);
		UE_LOG(LogTemp, Warning, TEXT("Operation Result Sended to Instigator"));
	}
	UE_LOG(LogTemp, Warning, TEXT(" Instigator does not implement IVOneOperativeInterface - PACKAGE MANAGER - PROCESS OPERATION RESULT"));
	
}

void UVOneOperativeManagerSubsystem::BroadcastToSubmitter(UVOneCompetenceOperation* OperationResult)
{
	//Not recommended to use a broadcast without filtering target
	
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);

	FGameplayTag ChannelTag = FGameplayTag::RequestGameplayTag(TEXT("AVOneCompetenceSystem.OperativePackageResult.Message"));  // You will need to assign this value as appropriate for your code
	FVOneOperativePackageResult OutgoingMessage;
	OutgoingMessage.OperationResult = OperationResult;
	MessageSubsystem.BroadcastMessage(ChannelTag, OutgoingMessage);
}



