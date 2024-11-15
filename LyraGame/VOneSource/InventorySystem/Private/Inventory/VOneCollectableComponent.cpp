// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Inventory/VOneCollectableComponent.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryItemDefinition.h"
#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryFragmentQuickBarIcon.h"

#include "VOneSource/InventorySystem/Public/Inventory/VOneInventoryFragmentQuickBarIcon.h"


// Sets default values for this component's properties
UVOneCollectableComponent::UVOneCollectableComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...


	// Initialize the widget component
	CollectableWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("CollectableWidgetComponent"));

	CollectableWidgetComponent->SetWidgetSpace(EWidgetSpace::World);
	CollectableWidgetComponent->SetDrawAtDesiredSize(true);
	CollectableWidgetComponent->SetVisibility(false);
}


// Called when the game starts
void UVOneCollectableComponent::BeginPlay()
{
	Super::BeginPlay();
	// ...
	CollectableWidgetComponent->SetupAttachment(GetOwner()->GetRootComponent());
}


// Called every frame
void UVOneCollectableComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                              FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UVOneCollectableComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor || OverlappedComponent)
	{
		ShowCollectableIcon();
	}
	
		
	
	
}

void UVOneCollectableComponent::ShowCollectableIcon()
{
	if (CollectableWidgetClass)
	{
		CollectableWidget = CreateWidget<UCommonActivatableWidget>(GetWorld(), CollectableWidgetClass);
		if (CollectableWidget)
		{

			
			CollectableWidget->AddToViewport();
		}
	}
	

	// if (CollectableWidgetClass)
	// {
	// 	UCommonActivatableWidget* Widget = CreateWidget<UCommonActivatableWidget>(GetWorld(), CollectableWidgetClass);
	// 	if (Widget)
	// 	{
	// 		CollectableWidgetComponent->SetWidget(Widget);
	// 		CollectableWidgetComponent->SetVisibility(true);
	// 	}
	// }

	
}

void UVOneCollectableComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	HideCollectableIcon();
}

void UVOneCollectableComponent::HideCollectableIcon()
{
	if (CollectableWidget)
	{
		CollectableWidget->RemoveFromParent();
		//CollectableWidget->RemoveFromViewport();
		CollectableWidget = nullptr;
	}

	// CollectableWidgetComponent->SetVisibility(false);
	// CollectableWidgetComponent->SetWidget(nullptr);
	//

	
}

