// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StateTreeComponent.h"
#include "VOneStateTreeComponent.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, EditInlineNew, ClassGroup = (VOneClass), meta = (DispalyName = "VOne StateTree Component", BlueprintSpawnableComponent)) 
class LYRAGAME_API UVOneStateTreeComponent : public UStateTreeComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	UFUNCTION(BlueprintCallable, Blueprintable, Category= "State Tree")
	void SetStateTree(UStateTree* NewStateTree);
};
