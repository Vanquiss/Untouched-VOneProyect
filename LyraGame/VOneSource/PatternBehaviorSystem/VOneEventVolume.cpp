// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneEventVolume.h"
#include "Character/LyraHeroComponent.h"
#include "Player/LyraPlayerBotController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameplayTagsModule.h"
#include "Character/LyraCharacter.h"
#include "VOneEventComponent.h"
#include "VOneEventVolume.h"

#include "Camera/LyraCameraComponent.h"
#include "GameFramework/GameplayMessageSubsystem.h"
class UVOneEventComponent;
void AVOneEventVolume::SetEventToVolume()
{

	StaticEventVolumeAsigned.EventName = EventName;
	StaticEventVolumeAsigned.Location = Location;
	StaticEventVolumeAsigned.EventID = EventID;
	StaticEventVolumeAsigned.bIsRoutine = bIsRoutine;
	StaticEventVolumeAsigned.bIsAlpha = bIsAlpha;
	StaticEventVolumeAsigned.bIsBravo = bIsBravo;
	StaticEventVolumeAsigned.bIsCharlie= bIsCharlie;
	StaticEventVolumeAsigned.bIsDelta = bIsDelta;
	StaticEventVolumeAsigned.SightCapacity = SightCapacity;
	StaticEventVolumeAsigned.EventDetectedByTheseIDs = EventDetectedByTheseIDs;
	
	HasAEventAsigned = true;


	
}

FVOneStaticEvent AVOneEventVolume::GetEventFromThisVolume()
{
	return StaticEventVolumeAsigned; 
}



void AVOneEventVolume::BeginPlay()
{
	Super::BeginPlay();
	
	HasAEventAsigned = false;
	SetEventToVolume();
	
}

void AVOneEventVolume::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	const APawn* Pawn = Cast<APawn>(OtherActor);

	if(!Pawn)
	{
		return;
	
	}
	
	if(!HasAEventAsigned)
	{
		SetEventToVolume();
	}
	
	if(HasAEventAsigned)
	{
		
		UVOneEventComponent* EventComponent = UVOneEventComponent::FindVOneEventComponent(OtherActor);
		if(EventComponent)
		{
			
			int32 EntityID = EventComponent->ThisEntityDynamicEvent.EventID;
			
			EventComponent->ThisEntityStaticEvent = StaticEventVolumeAsigned;
			FString name = EventComponent->ThisEntityStaticEvent.EventName;
			UE_LOG(LogTemp, Warning, TEXT("%s"), *name)
			
            //EventComponent->ThisEntityStaticEvent.EventDetectedByTheseIDs.Add(EntityID);

			UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
		
			FGameplayTag ChannelTag =  UGameplayTagsManager::Get().RequestGameplayTag(FName("PatternBehaviorSystem.VOneStaticEvent")); // You will need to assign this value as appropriate for your code
			// You will need to define the structure and fill out any members with data as appropriate for your code
		
			MessageSubsystem.BroadcastMessage(ChannelTag, EventComponent->ThisEntityStaticEvent);
			
		}else{UE_LOG(LogTemp, Warning, TEXT("None EventComponent"));}

		
	}
	
}

void AVOneEventVolume::NotifyActorEndOverlap(AActor* OtherActor)
{
	const APawn* Pawn = Cast<APawn>(OtherActor);

	if(!Pawn)
	{
		return;
	
	}


	 // if(ULyraHeroComponent* HeroComponent = ULyraHeroComponent::FindHeroComponent(OtherActor))
	 // {
	 // 	FVOneStaticEvent VoidEvent;
	 // 	HeroComponent->StaticEventAsignedToHero = VoidEvent;
	 // 		
	 // 	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	 //
	 // 	FGameplayTag ChannelTag =  UGameplayTagsManager::Get().RequestGameplayTag(FName("PatternBehaviorSystem.VOneStaticEvent")); // You will need to assign this value as appropriate for your code
	 // 	// You will need to define the structure and fill out any members with data as appropriate for your code
	 //
	 // 	MessageSubsystem.BroadcastMessage(ChannelTag, VoidEvent);
	 // }

	Super::NotifyActorEndOverlap(OtherActor);
}
