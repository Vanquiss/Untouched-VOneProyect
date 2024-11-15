// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VOneCombatAgentComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCombatAgentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UVOneCombatAgentComponent();


	///////////////////  Combat System  //////////////////////
	/// This Class is meant to define a combat agent,
	/// it does not execute actions but only checks, define and store the combat agent data
	/// When a Class wants to Attack using whatever method, if is a combat agent, it must call this component to check:
	/// ACTION TO/being EXECUTE/ed: Only refered by GameplayTags. It will validate if that action can be performed by this agent based
	/// on Agent's current state () and the action's requirements (Weapon Needed, Stats Needed).
	

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
