// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StateTree.h"
#include "VOneEventComponent.h"
#include "Components/ActorComponent.h"
#include "StateTreeModule/Public/StateTree.h"
#include "VOneStateComponent.generated.h"



USTRUCT(BlueprintType)
struct FVOneEntityProfileCard
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Basic Information ")	FString EntityName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Basic Information ")	FString EntityRank;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Basic Information ")	int32 EntityAge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Basic Information ")	FString Nationality;

	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Personal Details ")	FString Personality;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Personal Details ")	FString StoryBackGround;
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Physical Attributes ")	float Health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Physical Attributes ")	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Physical Attributes ")	float Strength;


	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Skills and Competencies ")	int32 Marksmanship; //85/100 por ejemplo

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Skills and Competencies ")	int32 Stealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Skills and Competencies ")	int32 TacticalKnowledge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Skills and Competencies ")	int32 Perception;

	

	// Equipment and Armament
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Equipment and Armament") 
	FString PrimaryWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Equipment and Armament") 
	FString SecondaryWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Equipment and Armament") 
	int32 PrimaryAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Equipment and Armament") 
	int32 SecondaryAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Equipment and Armament") 
	TArray<FString> AdditionalGear;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Equipment and Armament") 
	FString BodyArmor;



	
	// Status and Behavior
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Status and Behavior") 
	int32 CurrentStatus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Status and Behavior") 
	FString Morale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Status and Behavior") 
	FString AlertLevel;



	
	// Context and Assignments
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Context and Assignments") 
	FString CurrentLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Context and Assignments") 
	FString PatrolRoute;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Context and Assignments") 
	int32 MissionOrders;


	
	// Interactions and Communications
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Interactions and Communications") 
	int32 Communications;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity Profile | Interactions and Communications") 
	TArray<FString> NearbyComrades;

	FVOneEntityProfileCard()
	   : EntityName(TEXT("John Smith")),
		 EntityRank(TEXT("Sergeant")),
		 EntityAge(32),
		 Nationality(TEXT("United States")),
		 Personality(TEXT("Cautious and meticulous")),
		 StoryBackGround(TEXT("Veteran of multiple overseas missions")),
		 Health(100.0f),
		 Speed(6.0f),
		 Strength(80.0f),
		 Marksmanship(85),
		 Stealth(70),
		 TacticalKnowledge(90),
		 Perception(75),
		 PrimaryWeapon(TEXT("M4A1 Assault Rifle")),
		 SecondaryWeapon(TEXT("Glock 17 Pistol")),
		 PrimaryAmmo(30),
		 SecondaryAmmo(120),
		 AdditionalGear({TEXT("Fragmentation grenades"), TEXT("Tactical knife")}),
		 BodyArmor(TEXT("Level IIIA")),
		 CurrentStatus(-1),
		 Morale(TEXT("High")),
		 AlertLevel(TEXT("Moderate")),
		 CurrentLocation(TEXT("North Sector of the Base")),
		 PatrolRoute(TEXT("West Perimeter")),
		 MissionOrders(-1),
		 Communications(-1),
		 NearbyComrades({TEXT("Alpha Team"), TEXT("Rapid Response Unit")})
	{
	};	


	//Constructor
	FVOneEntityProfileCard(
		FString InEntityName,
		FString InEntityRank,
		int32 InEntityAge,
		FString InNationality,
		FString InPersonality,
		FString InStoryBackGround,
		float InHealth,
		float InSpeed,
		float InStrength,
		int32 InMarksmanship,
		int32 InStealth,
		int32 InTacticalKnowledge,
		int32 InPerception,
		FString InPrimaryWeapon,
		FString InSecondaryWeapon,
		int32 InPrimaryAmmo,
		int32 InSecondaryAmmo,
		TArray<FString> InAdditionalGear,
		FString InBodyArmor,
		int32 InCurrentStatus,
		FString InMorale,
		FString InAlertLevel,
		FString InCurrentLocation,
		FString InPatrolRoute,
		int32 InMissionOrders ,
		int32 InCommunications,
		TArray<FString> InNearbyComrades
	)
		: EntityName(InEntityName)
		, EntityRank(InEntityRank)
		, EntityAge(InEntityAge)
		, Nationality(InNationality)
		, Personality(InPersonality)
		, StoryBackGround(InStoryBackGround)
		, Health(InHealth)
		, Speed(InSpeed)
		, Strength(InStrength)
		, Marksmanship(InMarksmanship)
		, Stealth(InStealth)
		, TacticalKnowledge(InTacticalKnowledge)
		, Perception(InPerception)
		, PrimaryWeapon(InPrimaryWeapon)
		, SecondaryWeapon(InSecondaryWeapon)
		, PrimaryAmmo(InPrimaryAmmo)
		, SecondaryAmmo(InSecondaryAmmo)
		, AdditionalGear(InAdditionalGear)
		, BodyArmor(InBodyArmor)
		, CurrentStatus(InCurrentStatus)
		, Morale(InMorale)
		, AlertLevel(InAlertLevel)
		, CurrentLocation(InCurrentLocation)
		, PatrolRoute(InPatrolRoute)
		, MissionOrders(InMissionOrders)
		, Communications(InCommunications)
		, NearbyComrades(InNearbyComrades)
	{}
	
};





USTRUCT(BlueprintType)
struct FVOneEntityState
{
	GENERATED_BODY()

public:


	//Propiedades Generales

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") FVOneEntityProfileCard ProfileCardAsigned;


	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") FString StateName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") FGameplayTag StateTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") FGameplayTag StateGoalTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") int32 StateID;

	// Additional Natural Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Natural Properties") FString TriggerCondition;


	
	// Additional Contextual Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties") float AwarenessLevel;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties")	bool IsActive;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties")	int32 Priority;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties")	float InStateTime;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties") 
	float ReactionTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties") 
	FVector LastKnownPosition;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties") 
	FVOneDynamicEvent DynamicEventInstigator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties") 
	FVOneDynamicEvent ThisEntityDynamicEvent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Entity States | Particular Properties | Contextual Properties") 
	UStateTree* StateTreeAsigned;

	// Constructor predeterminado con valores por defecto
	FVOneEntityState()
		: ProfileCardAsigned(),
		  StateName(TEXT("Default Name")),
		  StateTag(FGameplayTag::RequestGameplayTag(FName("DefaultTag"))),
		  StateGoalTag(FGameplayTag::RequestGameplayTag(FName("DefaultGoalTag"))),
		  StateID(0),
	      DynamicEventInstigator(),
		  StateTreeAsigned(),
	      ThisEntityDynamicEvent(),
		  Priority(0),
		  Description(TEXT("Default Description.")),
		  TriggerCondition(TEXT("No perceived threats or tasks.")),
		  AwarenessLevel(0.0f),
		  IsActive(false),
		  InStateTime(0.0f),
		  ReactionTime(0.0f),
		  LastKnownPosition(FVector(0.0f, 0.0f, 0.0f))
	{
	}
	
	//Operators Overload
	
	bool operator<(const FVOneEntityState& Other ) const
	{
		if(Priority < Other.Priority)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	bool operator>(const FVOneEntityState& Other ) const
	{
		if(Priority > Other.Priority)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	bool operator==(const FVOneEntityState& Other ) const
	{
		if(Priority == Other.Priority)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

};





USTRUCT(BlueprintType)
struct FVOneContingentState
{
	GENERATED_BODY();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Routine States") 
	TArray<FVOneEntityState> RoutineStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Interest States")	
	TArray<FVOneEntityState> InterestStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Attention States")	
	TArray<FVOneEntityState> AttentionStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Caution States")	
	TArray<FVOneEntityState> CautionStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Investigation States")	
	TArray<FVOneEntityState> InvestigationStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Vigilance States")	
	TArray<FVOneEntityState> VigilanceStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Alert States")	
	TArray<FVOneEntityState> AlertStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Combat States")	
	TArray<FVOneEntityState> CombatStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Rest States")	
	TArray<FVOneEntityState> RestStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Defensive States")	
	TArray<FVOneEntityState> DefensiveStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Contingent States | Panic States")	
	TArray<FVOneEntityState> PanicStates;

	// Constructor predeterminado con valores por defecto
	FVOneContingentState()
		: RoutineStates(),
		  InterestStates(),
		  AttentionStates(),
		  CautionStates(),
		  InvestigationStates(),
		  VigilanceStates(),
		  AlertStates(),
		  CombatStates(),
		  RestStates(),
		  DefensiveStates(),
		  PanicStates()
	{
	}


	// Constructor
	FVOneContingentState(TArray<FVOneEntityState> InRoutineStates, 
						 TArray<FVOneEntityState> InInterestStates, 
						 TArray<FVOneEntityState> InAttentionStates, 
						 TArray<FVOneEntityState> InCautionStates, 
						 TArray<FVOneEntityState> InInvestigationStates, 
						 TArray<FVOneEntityState> InVigilanceStates, 
						 TArray<FVOneEntityState> InAlertStates, 
						 TArray<FVOneEntityState> InCombatStates, 
						 TArray<FVOneEntityState> InRestStates, 
						 TArray<FVOneEntityState> InDefensiveStates, 
						 TArray<FVOneEntityState> InPanicStates)
		: RoutineStates(InRoutineStates),
		  InterestStates(InInterestStates),
		  AttentionStates(InAttentionStates),
		  CautionStates(InCautionStates),
		  InvestigationStates(InInvestigationStates),
		  VigilanceStates(InVigilanceStates),
		  AlertStates(InAlertStates),
		  CombatStates(InCombatStates),
		  RestStates(InRestStates),
		  DefensiveStates(InDefensiveStates),
		  PanicStates(InPanicStates)
	{
	}


	

	
	
	
};



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable,BlueprintType )
class LYRAGAME_API UVOneStateComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UVOneStateComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;



public:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Entity States") TArray<FVOneEntityState> EntityStatesPrioritized;
public:
	int32 MaxPriorityStatesOnQueue = 0;
	

public:
	//Funciones de la clase



	/*~Managing Active States~*/

	//Dynamic of States Activation

	// Contingent State Is Active and Priority 0 ->  Add To List : Max Priority? No -> Add Another State : Max Priority? No , Add Another State : Max Priority? No ...
	// -> Event Execute First State -> Remove First State -> Sort Array -> Add Another State : Max Priority? YES -> Insert in First Position -> Repeat
	
	
	//Add a Active Contingent State to the array of EntityStatesPrioritized 
	UFUNCTION(BlueprintCallable, Category = "VOne States") void AddActiveState(FVOneEntityState EntityStateToAdd);

	
	//Remove a Active Contingent State from the array of EntityStatesPrioritized
	UFUNCTION(BlueprintCallable, Category = "VOne States") void RemoveActiveState(FVOneEntityState EntityStateToAdd);
	
	
	//This function should only sort the array of EntityStatesPrioritized by Priority,
	//There is no need of calling every time that we add or remove a state since we are only executing the first of the list
	//so itch time we add or remove we check if priority of the add/removed state is higher than the first of the list, if it is we insert nexto the first of the list 
	//if its not, we sort just before the next execution call
	UFUNCTION(BlueprintCallable, Category = "VOne States") void SortStates();

	UFUNCTION(BlueprintCallable, Category = "VOne States") FVOneEntityState ExecuteMaxPriorityActiveState();

	
	/*~END of Managing Active States~*/
	
		
};
