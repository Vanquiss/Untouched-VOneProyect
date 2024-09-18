// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "GameFramework/Volume.h"
#include "Character/LyraHeroComponent.h"
#include "VOneEventComponent.h"


#include "VOneEventVolume.generated.h"



class UVOneEventComponent;
class LyraHeroComponent;
class ALyraPlayerBotController;
struct FStaticEventProperty;


/**
 * 
 * El Volumen de evento es en la practica un cubo, utilizamos este cubo para establecer una zona perteneciente a un Evento Estatico concreto (StaticEventProperty)
 * Es decir, una zona de comportamiento especifico. El volumen detecta cuando un actor esta dentro del cubo sobreponiendoce
 * 
 * 
 * 

 */
UCLASS()
class LYRAGAME_API AVOneEventVolume : public AVolume
{
	GENERATED_BODY()

public:


	bool HasAEventAsigned = false;

	FVOneStaticEvent StaticEventVolumeAsigned;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	FString EventName;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	int32 EventID;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	FVector Location = GetActorLocation();

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsRoutine;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsAlpha;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsBravo;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsCharlie;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsDelta;

	

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Contextual")	float SightCapacity;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Contextual") TArray<int32> EventDetectedByTheseIDs;

	UFUNCTION(BlueprintCallable, Category = "VOne| Events")
	void SetEventToVolume(); //asigna una estructura de evento al volumen, debe 

	FVOneStaticEvent GetEventFromThisVolume();


	//~IVOneSetPlayerBotStaticEventInterface interface
	// virtual void SetStaticEvent(FVOneStaticEvent Event);
	//~End of IVOneSetPlayerBotStaticEventInterface interface

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

	
	
};
