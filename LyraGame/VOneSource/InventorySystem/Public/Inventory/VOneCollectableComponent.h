// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Components/ActorComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "VOneCollectableComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneCollectableComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UVOneCollectableComponent();

	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Collectable)
	TSubclassOf<UVOneInventoryItemDefinition> ItemDefinition;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(Blueprintable,EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> CollectableWidgetClass;
	
	UPROPERTY(VisibleAnywhere, Category = "Collectable")
	UCommonActivatableWidget* CollectableWidget;

	UPROPERTY()
	UWidgetComponent* CollectableWidgetComponent;

	UFUNCTION(BlueprintCallable)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void ShowCollectableIcon();

	
	UFUNCTION(BlueprintCallable)
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	void HideCollectableIcon();
};


