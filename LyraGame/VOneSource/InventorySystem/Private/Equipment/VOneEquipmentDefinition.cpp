// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneSource/InventorySystem/Public/Equipment/VOneEquipmentDefinition.h"
#include "VOneSource/InventorySystem/Public/Equipment/VOneEquipmentInstance.h"


UVOneEquipmentDefinition::UVOneEquipmentDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstanceType = UVOneEquipmentInstance::StaticClass();
}
