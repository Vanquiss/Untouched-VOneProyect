// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneInteractionCoreComponent.h"

#include "VOneInteract.h"
#include "VOneInteractionProfileComponent.h"
#include "GameFramework/GameplayMessageSubsystem.h"

// Sets default values for this component's properties
UVOneInteractionCoreComponent::UVOneInteractionCoreComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

bool UVOneInteractionCoreComponent::BuildConnection(FVOneConnectionTypeBuilder ConnectionTypeBuilder, FVOneInteractionTypeDefinition InteractionDefinition)
{

	

	//BUILD CONNECTION BASED ON CONNECTION TYPE: 

	//For Interactions where we want to garantee that the target can interact with the source,
	//we will use a Interface ConnectionType performing
	//a initial 3 way handshake to establish connection between source and target actors.
	
	//if we want a faster interaction process, we can send a Interaction message without knowing if the target can interact.
	//For that we will use a MessageChannel ConnectionType.
	
	if(ConnectionTypeBuilder.ConnectionType != EVOneConnectionType::None)
	{

		//If we don't have a InstigatorActor, we will use the owner of this component as the InstigatorActor, this way we can customize
		//specifiacally who sents the interaction message.
		if(ConnectionTypeBuilder.InstigatorActor == nullptr)
		{
			ConnectionTypeBuilder.InstigatorActor = this->GetOwner();
		}

		//If there is no Target Actor,we should check the connection type, since MessageChannels and Event Dispatcher
		//Do not require a reference of target actor, if none of these connection types are used, we should not allow communication.
		if(ConnectionTypeBuilder.TargetActor == nullptr)
		{
			if(ConnectionTypeBuilder.ConnectionType != EVOneConnectionType::MessageChannel && ConnectionTypeBuilder.ConnectionType != EVOneConnectionType::EventDispatcher && ConnectionTypeBuilder.ConnectionType !=EVOneConnectionType::TraceChannels)
			{
				return false;
			}
		}


		UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
		
		switch (ConnectionTypeBuilder.ConnectionType)
		{
			default:
				return false;
				break;
			case EVOneConnectionType::Interface:
				
				// Interface Connection
					
				if((ConnectionTypeBuilder.TargetActor != nullptr))
				{
					UVOneInteractionProfileComponent* TargetInteractionComponent = ConnectionTypeBuilder.TargetActor->FindComponentByClass<UVOneInteractionProfileComponent>();

					if(TargetInteractionComponent == nullptr)
					{
						return false;
					}

					
					if(TargetInteractionComponent->Implements<UVOneInteract>())
					{
						if(IVOneInteract* Interface = Cast<IVOneInteract>(TargetInteractionComponent))
						{
							Interface->Interaction(InteractionDefinition);
							return true;
						}
					}
				}
					
				return false;
				break;


			case EVOneConnectionType::MessageChannel:

			
				
				MessageSubsystem.BroadcastMessage(ConnectionTypeBuilder.MessageTag, InteractionDefinition);
				return true;
				break;
			case EVOneConnectionType::TraceChannels:

				AActor* ActorHit = ShapeTraceByChannel(ConnectionTypeBuilder.ShapeTraceParameters);

				if(ActorHit == nullptr)
				{
					return false;
				}
			
				FVOneConnectionTypeBuilder NewConnectionTypeBuilder;
				NewConnectionTypeBuilder.ConnectionType = EVOneConnectionType::Interface;
				NewConnectionTypeBuilder.InstigatorActor = this->GetOwner();
				NewConnectionTypeBuilder.TargetActor = ActorHit;
				
				bool result = BuildConnection(NewConnectionTypeBuilder, InteractionDefinition);
				if(result)
				{
					return true;
				}
			break;
		}
	}

	return false;
}

AActor* UVOneInteractionCoreComponent::ShapeTraceByChannel(FVOneShapeTraceParameters ShapeTraceParameters)
{
	
	FVector Start = ShapeTraceParameters.Start;
	FVector End = ShapeTraceParameters.End;
	FCollisionQueryParams TraceParams = FCollisionQueryParams::DefaultQueryParam;
	TraceParams.AddIgnoredActors(ShapeTraceParameters.ActorsToIgnore);
	TraceParams.bTraceComplex = ShapeTraceParameters.bTraceComplex;
	ECollisionChannel TraceChannel = ShapeTraceParameters.CollisionChannel;
	FHitResult HitResult;

	bool bHit = false;

	switch (ShapeTraceParameters.ShapeTraceType)
	{
		default:
			break;
		case EVOneShapeTraceType::LineTrace:

			bHit = GetWorld()->LineTraceSingleByChannel
			(
			HitResult, 
			Start,
			End,
			TraceChannel, 
			TraceParams
			);

			DrawDebugLine(
			  GetWorld(),
			  Start,
			  End,
			  FColor::Red,
			  false, -1, 0,
			  12.333
			 );


		
		
			break;
		case EVOneShapeTraceType::SphereTrace:

			bHit = GetWorld()->SweepSingleByChannel
			(
			HitResult, 
			Start,
			End,
			FQuat::Identity,
			TraceChannel, 
			FCollisionShape::MakeSphere(ShapeTraceParameters.Radius),
			TraceParams
			);


			DrawDebugSphere(
			   GetWorld(),
			   Start,
			   ShapeTraceParameters.Radius,
			   32,
			   FColor::Red,
			   false, -1, 0,
			   1
		   );
			
			break;
		
	}
	
	if (bHit)
	{
		// Se detectó una colisión
		AActor* ActorHit= HitResult.GetActor();
		return ActorHit;
		
	}

	return nullptr;
}


// Called when the game starts
void UVOneInteractionCoreComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UVOneInteractionCoreComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

