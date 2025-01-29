// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOnePickupDefinition.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "VOneItemSpawner.generated.h"

UCLASS()
class LYRAGAME_API AVOneItemSpawner : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AVOneItemSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


protected:
	

public:

	//Data asset used to configure a Weapon Spawner
	UPROPERTY(BlueprintReadWrite,VisibleAnywhere,Category = "VOne|ItemPickup")
	TObjectPtr<UVOneItemPickupDefinition> ItemDefinition;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void OnConstruction(const FTransform& Transform) override;

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "VOne|ItemPickup")
	bool bIsItemAvailable;

	//The amount of time between weapon pickup and weapon spawning in seconds
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VOne|ItemPickup")
	float CoolDownTime;

	//Delay between when the weapon is made available and when we check for a pawn standing in the spawner. Used to give the bIsWeaponAvailable OnRep time to fire and play FX. 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VOne|vItemPickup")
	float CheckExistingOverlapDelay;

	//Used to drive weapon respawn time indicators 0-1
	UPROPERTY(BlueprintReadOnly, Transient, Category = "VOne|ItemPickup")
	float CoolDownPercentage;

public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VOne|ItemPickup")
	TObjectPtr<UStaticMeshComponent> PadMesh;

	UPROPERTY(BlueprintReadWrite,VisibleAnywhere, Category = "VOne|ItemPickup")
	TObjectPtr<UStaticMeshComponent> ItemMesh;

	
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = "true", Category = "VOne|ItemPickup"))
	// TObjectPtr<UBoxComponent> CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess = "true", Category = "VOne|ItemPickup"))
	bool UseBoxCollision = true;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "VOne|ItemPickup")
	float WeaponMeshRotationSpeed;

	FTimerHandle CoolDownTimerHandle;

	FTimerHandle CheckOverlapsDelayTimerHandle;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepHitResult);

	//Check for pawns standing on pad when the weapon is spawned. 
	void CheckForExistingOverlaps();

	UFUNCTION(BlueprintNativeEvent)
	void AttemptPickUpWeapon(APawn* Pawn);

	UFUNCTION(BlueprintImplementableEvent, Category = "VOne|ItemPickup")
	bool GiveItem(TSubclassOf<UVOneInventoryItemDefinition> ItemClass, APawn* ReceivingPawn);

	void StartCoolDown();

	UFUNCTION(BlueprintCallable, Category = "VOne|ItemPickup")
	void ResetCoolDown();

	UFUNCTION()
	void OnCoolDownTimerComplete();

	void SetItemPickupVisibility(bool bShouldBeVisible);

	UFUNCTION(BlueprintNativeEvent, Category = "VOne|ItemPickup")
	void PlayPickupEffects();

	UFUNCTION(BlueprintNativeEvent, Category = "VOne|ItemPickup")
	void PlayRespawnEffects();

	// UFUNCTION()
	// void OnRep_WeaponAvailability();

	/** Searches an item definition type for a matching stat and returns the value, or 0 if not found */
	//UFUNCTION(BlueprintCallable, BlueprintPure, Category = "VOne|ItemPickup")
	//static int32 GetDefaultStatFromItemDef(const TSubclassOf<ULyraInventoryItemDefinition> WeaponItemClass, FGameplayTag StatTag);
};
