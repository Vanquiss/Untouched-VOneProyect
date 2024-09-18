// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/PatternBehaviorSystem/VOneEventComponent.h"

// Sets default values for this component's properties
UVOneEventComponent::UVOneEventComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


TArray<int32> UVOneEventComponent::VOneReciveID(int32 ID, FVOneDynamicEvent RecivedDynamicEvent)
{
	RecivedDynamicEvent.EventDetectedByTheseIDs.Add(ID);

	return RecivedDynamicEvent.EventDetectedByTheseIDs;
}

void UVOneEventComponent::VOneRegisterDynamicEvent(FVOneDynamicEvent RecivedDynamicEvent)
{
	DynamicEventsRegistered.Add(RecivedDynamicEvent);
}

TArray<FVOneDynamicEvent> UVOneEventComponent::GetDynamicEventsRegistered()
{
	if(!DynamicEventsRegistered.IsEmpty())
	{
		return DynamicEventsRegistered;	
	}else
	{
		UE_LOG(LogTemp, Warning, TEXT("None Dynamic Events Registered "));
		return DynamicEventsRegistered;	
	}
	
}

// Called when the game starts
void UVOneEventComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UVOneEventComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

