// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VOneEventComponent.generated.h"



USTRUCT(BlueprintType)
struct FVOneDynamicEvent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	FString EventName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	int32 EventID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool PriorityLevel;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsInteresting;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsAttractive;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsDangerous;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsSuspicious;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsEnemy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsAllied;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsHumanoid;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsObject;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsEvidence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsUnpredictable;

	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") float Visibility;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") float SightCapacity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") float Height;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") float Weight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") FVector FVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool bIsSneaky;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool bIsArmed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool bIsInDisguise;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool bIsHacker;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool bIsCovered;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool AggresionLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") int InjuryStatus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") bool MissionStatus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") FVector FLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") FVector FRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual") TArray<int32> EventDetectedByTheseIDs;

	

	
	

	
	



	// Constructor
	FVOneDynamicEvent(
	FString InEventName = "DefaultEvent",
	int32 InEventID = 0,
	bool InPriorityLevel = false,
	bool InIsInteresting = false,
	bool InIsAttractive = false,
	bool InIsDangerous = false,
	bool InIsSuspicious = false,
	bool InIsEnemy = false,
	bool InIsAllied = false,
	bool InIsHumanoid = false,
	bool InIsObject = false,
	bool InIsWeapon = false,
	bool InIsEvidence = false,
	bool InIsUnpredictable = false,
	float InVisibility = 0.0f,
	float InSightCapacity = 0.0f,
	float InHeight = 0.0f,
	float InWeight = 0.0f,
	FVector InFVelocity = FVector::ZeroVector,
	bool InIsSneaky = false,
	bool InIsArmed = false,
	bool InIsInDisguise = false,
	bool InIsHacker = false,
	bool InIsCovered = false,
	bool InAggresionLevel = false,
	int32 InInjuryStatus = 0,
	bool InMissionStatus = false,
	FVector InFLocation = FVector::ZeroVector,
	FVector InFRotation = FVector::ZeroVector,
	TArray<int32> InEventDetectedByTheseIDs = TArray<int32>()
)
	: EventName(InEventName),
	  EventID(InEventID),
	  PriorityLevel(InPriorityLevel),
	  bIsInteresting(InIsInteresting),
	  bIsAttractive(InIsAttractive),
	  bIsDangerous(InIsDangerous),
	  bIsSuspicious(InIsSuspicious),
	  bIsEnemy(InIsEnemy),
	  bIsAllied(InIsAllied),
	  bIsHumanoid(InIsHumanoid),
	  bIsObject(InIsObject),
	  bIsWeapon(InIsWeapon),
	  bIsEvidence(InIsEvidence),
	  bIsUnpredictable(InIsUnpredictable),
	  Visibility(InVisibility),
	  SightCapacity(InSightCapacity),
	  Height(InHeight),
	  Weight(InWeight),
	  FVelocity(InFVelocity),
	  bIsSneaky(InIsSneaky),
	  bIsArmed(InIsArmed),
	  bIsInDisguise(InIsInDisguise),
	  bIsHacker(InIsHacker),
	  bIsCovered(InIsCovered),
	  AggresionLevel(InAggresionLevel),
	  InjuryStatus(InInjuryStatus),
	  MissionStatus(InMissionStatus),
	  FLocation(InFLocation),
	  FRotation(InFRotation),
	  EventDetectedByTheseIDs(InEventDetectedByTheseIDs)
	{
	}
};




USTRUCT(BlueprintType)
struct FVOneStaticEvent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	FString EventName;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	int32 EventID;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	FVector Location;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsRoutine;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsAlpha;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsBravo;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsCharlie;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Natural")	bool bIsDelta;



	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Contextual")	float SightCapacity;


	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Properties| Contextual") TArray<int32> EventDetectedByTheseIDs;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties| Contextual")	float ;
	
	
	
	// Constructor
	FVOneStaticEvent(
   FString InEventName = "DefaultEvent",
   int32 InEventID = 0,
   bool InIsRoutine = false,
   bool InIsAlpha = false,
   bool InIsBravo = false,
   bool InIsCharlie = false,
   FVector InLocation = FVector::Zero(), // Mover antes de bIsDelta
   bool InIsDelta = false, // Mover después de InLocation
   float InSightCapacity = 0.0,
   TArray<int32> InEventDetectedByTheseIDs = TArray<int32>()
)
   : EventName(InEventName),
	 EventID(InEventID),
	 bIsRoutine(InIsRoutine),
	 bIsAlpha(InIsAlpha),
	 bIsBravo(InIsBravo),
	 bIsCharlie(InIsCharlie),
	 Location(InLocation), // Mover aquí
	 bIsDelta(InIsDelta), // Mover después de Location
	 SightCapacity(InSightCapacity),
	 EventDetectedByTheseIDs(InEventDetectedByTheseIDs)
	{
	}
};






UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) , BlueprintType, Blueprintable)
class LYRAGAME_API UVOneEventComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UVOneEventComponent();


	//ATRIBUTES//

public:

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "VOne| Events")
	FVOneDynamicEvent ThisEntityDynamicEvent;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "VOne| Events")
	FVOneStaticEvent ThisEntityStaticEvent;


	
	TArray<FVOneDynamicEvent> DynamicEventsRegistered;


	//METHODS//

public:

	/** Returns the hero component if one exists on the specified actor. */
	UFUNCTION(BlueprintPure, Category = "Lyra|Hero")
	static UVOneEventComponent* FindVOneEventComponent(const AActor* Actor) { return (Actor ? Actor->FindComponentByClass<UVOneEventComponent>() : nullptr); }

	UFUNCTION(BlueprintCallable, Category = "VOne|Events")
	TArray<int32> VOneReciveID(int32 ID, FVOneDynamicEvent DynamicEvent);

	UFUNCTION(BlueprintCallable, Category = "VOne|Events")
	void VOneRegisterDynamicEvent(FVOneDynamicEvent DynamicEvent);

	UFUNCTION(BlueprintCallable, Category = "VOne|Events")
	TArray<FVOneDynamicEvent> GetDynamicEventsRegistered();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
