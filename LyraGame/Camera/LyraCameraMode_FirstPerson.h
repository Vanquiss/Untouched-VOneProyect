// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Camera/LyraCameraMode.h"
#include "CoreMinimal.h"
#include "Curves/CurveFloat.h"
#include "Curves/CurveVector.h"
#include "DrawDebugHelpers.h"
#include "LyraCameraMode_FirstPerson.generated.h"

class UCurveVector;
/**
 * 
 */
UCLASS(Abstract, Blueprintable)
class LYRAGAME_API ULyraCameraMode_FirstPerson : public ULyraCameraMode
{
	GENERATED_BODY()

public:
	

protected:

	virtual void UpdateView(float DeltaTime) override;
	void UpdateForTarget(float DeltaTime);


public:

	//UFUNCTION(BlueprintCallable, Category ="First Person")
	void InitializeSkeletalMesh();
	void UpdateCameraToSocketPlacement();

protected:

	USkeletalMeshComponent* SkeletalMeshComponent;
	bool bSocketInitialized = false;

	UPROPERTY(EditDefaultsOnly, Category = "First Person", Meta = (EditCondition = "!bUseRuntimeFloatCurves"))
	TObjectPtr<const UCurveVector> TargetOffsetCurve;


	// UE-103986: Live editing of RuntimeFloatCurves during PIE does not work (unlike curve assets).
	// Once that is resolved this will become the default and TargetOffsetCurve will be removed.
	UPROPERTY(EditDefaultsOnly, Category = "First Person")
	bool bUseRuntimeFloatCurves;

	UPROPERTY(EditDefaultsOnly, Category = "First Person", Meta = (EditCondition = "bUseRuntimeFloatCurves"))
	FRuntimeFloatCurve TargetOffsetX;

	UPROPERTY(EditDefaultsOnly, Category = "First Person", Meta = (EditCondition = "bUseRuntimeFloatCurves"))
	FRuntimeFloatCurve TargetOffsetY;

	UPROPERTY(EditDefaultsOnly, Category = "First Person", Meta = (EditCondition = "bUseRuntimeFloatCurves"))
	FRuntimeFloatCurve TargetOffsetZ;

	// Alters the speed that a crouch offset is blended in or out
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "First Person")
	float CrouchOffsetBlendMultiplier = 5.0f;



public:

	ULyraCameraMode_FirstPerson();
};
