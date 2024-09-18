// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/PatternBehaviorSystem/VOneStateTreeComponent.h"

void UVOneStateTreeComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UVOneStateTreeComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UVOneStateTreeComponent::SetStateTree(UStateTree* NewStateTree)
{

	StateTreeRef.SetStateTree(NewStateTree);
	InitializeComponent();
}
