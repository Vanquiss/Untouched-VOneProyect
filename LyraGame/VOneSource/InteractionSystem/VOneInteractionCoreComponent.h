// Fill out your copyright notice in the Description page of Project Settings.


#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StructUtils.h"
#include "VOneActionType.h"
#include "CollisionQueryParams.h"
#include "Components/ActorComponent.h"
#include "VOneInteractionCoreComponent.generated.h"



//Used for specifie the shape type for tracing 
UENUM(BlueprintType)
enum class EVOneShapeTraceType : uint8
{
	None UMETA(DisplayName = "None"),
	LineTrace UMETA(DisplayName = "LineTrace"),
	SphereTrace UMETA(DisplayName = "SphereTrace"),
	CapsuleTrace UMETA(DisplayName = "CapsuleTrace"),
	BoxTrace UMETA(DisplayName = "TraceChannels"),
	ProfileTrace UMETA(DisplayName = "TraceProfile"),
	
};




/**
 * Shape trace Parameteres are used to define the shape of the trace, the start and end points, the radius and half height of the shape.
 * This Struct is storage in a ConnectionBuilder, which is used to define the connection between two actors.
 * 
 */

USTRUCT(BlueprintType)
struct FVOneShapeTraceParameters
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	EVOneShapeTraceType ShapeTraceType;

	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FVector Start;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FVector End;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	float Radius;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	float HalfHeight;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FName ProfileName;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TEnumAsByte<ECollisionChannel> CollisionChannel;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TArray<AActor*> ActorsToIgnore;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TArray<FHitResult> HitResults;

	//
	// UPROPERTY(BlueprintReadWrite, Category = Interaction)
	// FCollisionQueryParams TraceParams;
	
	// UPROPERTY(BlueprintReadWrite, Category = Interaction)
	// FCollisionObjectQueryParams ObjectQueryParams;
	//
	// UPROPERTY(BlueprintReadWrite, Category = Interaction)
	// FCollisionResponseParams ResponseParams;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	bool bTraceComplex;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	bool bTraceAsyncScene;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	bool bReturnPhysicalMaterial;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	bool bIgnoreSelf;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	bool bUseAsyncScene;

	
};


//Connection Type is used in a ConnectionBuilder Struct, based on what type is seted in this enum,
//the BuildConection Function will create a connection between two actors USING the corresponeing parameters storaged in ConnectionBuilder Struct.
UENUM(BlueprintType)
enum class EVOneConnectionType : uint8
{
	None UMETA(DisplayName = "None"),
	Interface UMETA(DisplayName = "Interface"),
	EventDispatcher UMETA(DisplayName = "EventDispatcher"),
	MessageChannel UMETA(DisplayName = "MessageChannels"),
	TraceChannels UMETA(DisplayName = "TraceChannels"),
	TraceProfile UMETA(DisplayName = "TraceProfile"),
};


//The first element from this struct define the connection type to use, the rest is the corresponding parameters to each type of connection.
USTRUCT(BlueprintType)
struct FVOneConnectionTypeBuilder
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	EVOneConnectionType ConnectionType;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FGameplayTag MessageTag;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* InstigatorActor; 
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* TargetActor; 

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TEnumAsByte<ETraceTypeQuery> TraceChannel;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FName TraceProfileName;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FVOneShapeTraceParameters ShapeTraceParameters;
};


USTRUCT(BlueprintType)
struct FVOneListOfReactions
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TArray<TSubclassOf<AVOneActionType>> Reactions;

};


//This is the piece of information that must be sended by instigator actor and received by Target actor.  
USTRUCT(BlueprintType)
struct FVOneInteractionTypeDefinition
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FString InteractionName;
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FString InteractionCategory;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* SourceActor;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	AActor* TargetActor;
	
	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TArray<TSubclassOf<AVOneActionType>> ActionTypeFragments;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	TMap<TSubclassOf<AVOneActionType>, FVOneListOfReactions> Action_ReactionListAllowed;

	UPROPERTY(BlueprintReadWrite, Category = Interaction)
	FVOneActionContextData ActionContextData;
	
};






UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneInteractionCoreComponent : public UActorComponent
{
	GENERATED_BODY()
private:
	// UPROPERTY(BlueprintReadWrite, Category = Interaction)
	// EVOneConnectionType ConnectionType;
	//
	// UPROPERTY(BlueprintReadWrite, Category = Interaction)
	// FVOneConnectionTypeBuilder ConnectionTypeBuilder;
public:
	// Sets default values for this component's properties
	UVOneInteractionCoreComponent();

	UFUNCTION(BlueprintCallable, Category = Interaction)
	bool BuildConnection(FVOneConnectionTypeBuilder ConnectionTypeBuilder, FVOneInteractionTypeDefinition InteractionDefinition);


private:
	UFUNCTION(BlueprintCallable, Category = Interaction)
	AActor* ShapeTraceByChannel(FVOneShapeTraceParameters ShapeTraceParameters);

	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
