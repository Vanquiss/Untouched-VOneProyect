// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Equipment/VOneItemSpawner.h"

#include "LyraLogChannels.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"


// Sets default values
AVOneItemSpawner::AVOneItemSpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	ItemMesh->SetSimulatePhysics(true);
	RootComponent = ItemMesh;
	
	// if(UseBoxCollision)
	// {
	// 	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	// 	CollisionBox->InitBoxExtent(FVector(50.0f, 50.0f, 50.0f));
	// 	CollisionBox->SetShouldUpdatePhysicsVolume(true);
	//
	// 	CollisionBox->SetSimulatePhysics(true);
	// 	
	// 	CollisionBox->SetCanEverAffectNavigation(false);
	// 	CollisionBox->bDynamicObstacle = true;
	// 	RootComponent = CollisionBox;
	// }
	// else
	// {
	// 	// CollisionCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCapsule"));
	// 	// //CollisionCapsule->SetupAttachment(RootComponent);
	// 	//
	// 	// //ItemMesh->SetupAttachment(CollisionCapsule);
	// 	// //ItemMesh->SetupAttachment(RootComponent);
	// 	// CollisionCapsule->InitCapsuleSize(34.0f, 88.0f);
	// 	// //CollisionCapsule->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	// 	//
	// 	// //CollisionCapsule->CanCharacterStepUpOn = ECB_No;
	// 	// CollisionCapsule->SetShouldUpdatePhysicsVolume(true);
	// 	// CollisionCapsule->SetCanEverAffectNavigation(false);
	// 	// CollisionCapsule->bDynamicObstacle = true;
	// 	// RootComponent = CollisionCapsule;
	// }
	//
	

	WeaponMeshRotationSpeed = 40.0f;
	CoolDownTime = 30.0f;
	CheckExistingOverlapDelay = 0.25f;
	bIsItemAvailable = true;
	bReplicates = true;
}

// Called when the game starts or when spawned
void AVOneItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	if (ItemDefinition && ItemDefinition->InventoryItemDefinition)
	{
		CoolDownTime = ItemDefinition->SpawnCoolDownSeconds;	
	}
	else if (const UWorld* World = GetWorld())
	{
		if (!World->IsPlayingReplay())
		{
			UE_LOG(LogLyra, Error, TEXT("'%s' does not have a valid weapon definition! Make sure to set this data on the instance!"), *GetNameSafe(this));	
		}
	}
}

void AVOneItemSpawner::EndPlay(const EEndPlayReason::Type EndPlayReason)
{

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CoolDownTimerHandle);
		World->GetTimerManager().ClearTimer(CheckOverlapsDelayTimerHandle);
	}
	
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void AVOneItemSpawner::Tick(float DeltaTime)
{
	
	Super::Tick(DeltaTime);
	//Update the CoolDownPercentage property to drive respawn time indicators
    UWorld* World = GetWorld();
    if (World->GetTimerManager().IsTimerActive(CoolDownTimerHandle))
    {
    	CoolDownPercentage = 1.0f - World->GetTimerManager().GetTimerRemaining(CoolDownTimerHandle)/CoolDownTime;
    }

    ItemMesh->AddRelativeRotation(FRotator(0.0f, World->GetDeltaSeconds() * WeaponMeshRotationSpeed, 0.0f));
}

void AVOneItemSpawner::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if (ItemDefinition != nullptr && ItemDefinition->DisplayMesh != nullptr)
	{
		ItemMesh->SetStaticMesh(ItemDefinition->DisplayMesh);
		//ItemMesh->SetRelativeLocation(ItemDefinition->WeaponMeshOffset);
		ItemMesh->SetRelativeScale3D(ItemDefinition->WeaponMeshScale);
	}
	
	
}

void AVOneItemSpawner::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                      UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepHitResult)
{
}

void AVOneItemSpawner::CheckForExistingOverlaps()
{
	TArray<AActor*> OverlappingActors;
	GetOverlappingActors(OverlappingActors, APawn::StaticClass());

	for (AActor* OverlappingActor : OverlappingActors)
	{
		AttemptPickUpWeapon(Cast<APawn>(OverlappingActor));
	}
}

void AVOneItemSpawner::StartCoolDown()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(CoolDownTimerHandle, this, &AVOneItemSpawner::OnCoolDownTimerComplete, CoolDownTime);
	}
}

void AVOneItemSpawner::ResetCoolDown()
{
	UWorld* World = GetWorld();

	if (World)
	{
		World->GetTimerManager().ClearTimer(CoolDownTimerHandle);
	}

	if (GetLocalRole() == ROLE_Authority)
	{
		bIsItemAvailable = true;
		PlayRespawnEffects();
		SetItemPickupVisibility(true);

		if (World)
		{
			World->GetTimerManager().SetTimer(CheckOverlapsDelayTimerHandle, this, &AVOneItemSpawner::CheckForExistingOverlaps, CheckExistingOverlapDelay);
		}
	}

	CoolDownPercentage = 0.0f;
}

void AVOneItemSpawner::OnCoolDownTimerComplete()
{
	ResetCoolDown();
}

void AVOneItemSpawner::SetItemPickupVisibility(bool bShouldBeVisible)
{
	ItemMesh->SetVisibility(bShouldBeVisible, true);
}

// void AVOneItemSpawner::OnRep_WeaponAvailability()
// {
// }

// int32 AVOneItemSpawner::GetDefaultStatFromItemDef(const TSubclassOf<ULyraInventoryItemDefinition> WeaponItemClass,
// 	FGameplayTag StatTag)
// {
// }

void AVOneItemSpawner::PlayRespawnEffects_Implementation()
{
	if (ItemDefinition != nullptr)
	{
		USoundBase* RespawnSound = ItemDefinition->RespawnedSound;
		if (RespawnSound != nullptr)
		{
			UGameplayStatics::PlaySoundAtLocation(this, RespawnSound, GetActorLocation());
		}

		UNiagaraSystem* RespawnEffect = ItemDefinition->RespawnedEffect;
		if (RespawnEffect != nullptr)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, RespawnEffect, ItemMesh->GetComponentLocation());
		}
	}
}

void AVOneItemSpawner::PlayPickupEffects_Implementation()
{
	if (ItemDefinition != nullptr)
	{
		USoundBase* PickupSound = ItemDefinition->PickedUpSound;
		if (PickupSound != nullptr)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
		}

		UNiagaraSystem* PickupEffect = ItemDefinition->PickedUpEffect;
		if (PickupEffect != nullptr)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, PickupEffect, ItemMesh->GetComponentLocation());
		}
	}
}

void AVOneItemSpawner::AttemptPickUpWeapon_Implementation(APawn* Pawn)
{
}

