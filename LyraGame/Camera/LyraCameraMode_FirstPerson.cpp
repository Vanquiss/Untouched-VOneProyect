// Fill out your copyright notice in the Description page of Project Settings.


#include "LyraCameraMode_FirstPerson.h"
#include "Camera/LyraCameraMode.h"
#include "Components/PrimitiveComponent.h"
#include "Camera/LyraPenetrationAvoidanceFeeler.h"
#include "Curves/CurveVector.h"
#include "Engine/Canvas.h"
#include "GameFramework/CameraBlockingVolume.h"

#include "GameFramework/Controller.h"
#include "GameFramework/Character.h"
#include "Math/RotationMatrix.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LyraCameraMode_FirstPerson)




void ULyraCameraMode_FirstPerson::UpdateView(float DeltaTime)
{

	UpdateForTarget(DeltaTime);
	

	FVector PivotLocation = GetPivotLocation();
	FRotator PivotRotation = GetPivotRotation();

	PivotRotation.Pitch = FMath::ClampAngle(PivotRotation.Pitch, ViewPitchMin, ViewPitchMax);


	/*View.Location = PivotLocation;
	View.Rotation = PivotRotation;
	View.ControlRotation = View.Rotation;*/
	InitializeSkeletalMesh();

	UpdateCameraToSocketPlacement();
	View.FieldOfView = FieldOfView;





	// Apply third person offset using pitch.
	if (!bUseRuntimeFloatCurves)
	{
		if (TargetOffsetCurve)
		{
			const FVector TargetOffset = TargetOffsetCurve->GetVectorValue(PivotRotation.Pitch);
			View.Location = PivotLocation + PivotRotation.RotateVector(TargetOffset);
		}
	}
	else
	{
		FVector TargetOffset(0.0f);

		TargetOffset.X = TargetOffsetX.GetRichCurveConst()->Eval(PivotRotation.Pitch);
		TargetOffset.Y = TargetOffsetY.GetRichCurveConst()->Eval(PivotRotation.Pitch);
		TargetOffset.Z = TargetOffsetZ.GetRichCurveConst()->Eval(PivotRotation.Pitch);

		View.Location = PivotLocation + PivotRotation.RotateVector(TargetOffset);
	}



}

void ULyraCameraMode_FirstPerson::UpdateForTarget(float DeltaTime)
{
}

void ULyraCameraMode_FirstPerson::InitializeSkeletalMesh()
{

	if (!bSocketInitialized)
	{
		// Obtener el actor objetivo (puede ser el jugador, por ejemplo)
		AActor* TargetActor = GetTargetActor();

		if (TargetActor)
		{
			// Obtener el componente de esqueleto del actor objetivo (suponiendo que LyraStarterGame tiene un componente de esqueleto)
			SkeletalMeshComponent = TargetActor->FindComponentByClass<USkeletalMeshComponent>();
			bSocketInitialized = true;
		}
	}
}

void ULyraCameraMode_FirstPerson::UpdateCameraToSocketPlacement()
{
	if (SkeletalMeshComponent)
	{
		
		FName SocketName = FName("FP_Camera_socket");
		if(SocketName.IsValid())
		{
			FTransform SocketTransform = SkeletalMeshComponent->GetSocketTransform(SocketName);
			// Actualizar la vista con la posici�n y la rotaci�n del socket
			if(SocketTransform.IsValid())
			{
				View.Location = SocketTransform.GetLocation();
                //View.Rotation = SocketTransform.GetRotation().Rotator();
                View.ControlRotation = View.Rotation;
                FRotator PivotRotation = GetPivotRotation();
        
                PivotRotation.Pitch = FMath::ClampAngle(PivotRotation.Pitch, ViewPitchMin, ViewPitchMax);
                View.FieldOfView = FieldOfView;
                View.Rotation = PivotRotation;
        
                View.ControlRotation = View.Rotation;
			}
            
		}
		

		

	}

}

ULyraCameraMode_FirstPerson::ULyraCameraMode_FirstPerson()
{
	TargetOffsetCurve = nullptr;
}
