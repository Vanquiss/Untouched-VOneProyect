// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/PatternBehaviorSystem/VOneStateComponent.h"



// Sets default values for this component's properties
UVOneStateComponent::UVOneStateComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UVOneStateComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UVOneStateComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}






void UVOneStateComponent::AddActiveState(FVOneEntityState EntityStateToAdd)
{

	if(!EntityStateToAdd.IsActive) return;

	if(EntityStatesPrioritized.Contains(EntityStateToAdd))
	{
		//State already on the list, no need to execute again
		return;
	}
	
	if(EntityStatesPrioritized.Num() == 0)
	{
		EntityStatesPrioritized.Add(EntityStateToAdd);
		return;
	}

	FVOneEntityState FirstStateOfTheList = EntityStatesPrioritized[0];

	//Operators > == < compare priorities of states
	if(EntityStateToAdd > FirstStateOfTheList)
	{
		EntityStatesPrioritized.Insert(EntityStateToAdd, 0);
		
	}else if(EntityStateToAdd < FirstStateOfTheList)
	{
		EntityStatesPrioritized.Add(EntityStateToAdd);
		
	}else if(EntityStateToAdd == FirstStateOfTheList)
	{

		
		if( (MaxPriorityStatesOnQueue + 1) <= EntityStatesPrioritized.Num() )
		{
			//State has same priority as the first state on the list, it should be insert right next to it.
			//but if other states on the same context are already next to it with same priotity, we need to insert the new state at the end of queue
			EntityStatesPrioritized.Insert(EntityStateToAdd, MaxPriorityStatesOnQueue + 1);
		}
	}
		
	
	
}

void UVOneStateComponent::RemoveActiveState(FVOneEntityState EntityStateToAdd)
{
	EntityStatesPrioritized.Remove(EntityStateToAdd); 
	

}

void UVOneStateComponent::SortStates()
{
	//Sorts the states by priority, States Struct has < Operator overloaded 
	EntityStatesPrioritized.Sort();
}

FVOneEntityState UVOneStateComponent::ExecuteMaxPriorityActiveState()
{
	if( (MaxPriorityStatesOnQueue - 1) != 0 )
	{
		MaxPriorityStatesOnQueue -= 1;
		return EntityStatesPrioritized[0];
	}else
	{
		MaxPriorityStatesOnQueue = 0;
		UE_LOG(LogTemp, Warning, TEXT("Error: No State to Execute"));
		return FVOneEntityState();
	}
	
	
	
}

