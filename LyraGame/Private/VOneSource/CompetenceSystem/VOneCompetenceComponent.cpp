// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/CompetenceSystem/VOneCompetenceComponent.h"


// Sets default values for this component's properties
UVOneCompetenceComponent::UVOneCompetenceComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UVOneCompetenceComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UVOneCompetenceComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                             FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

