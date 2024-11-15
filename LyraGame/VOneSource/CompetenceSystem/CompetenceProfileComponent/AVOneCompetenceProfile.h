// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "VOneAbilitySet.h"
#include "Components/ActorComponent.h"

#include "VOneRequirementType.h"
#include "AVOneCompetenceProfile.generated.h"


UCLASS(BlueprintType,Blueprintable,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API AVOneCompetenceProfile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	AVOneCompetenceProfile();
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Competence Profile | Competence Name Tag")
	FGameplayTag CompetenceTag;
	
	//Modular Requirements
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Competence Profile | Requirements")
	TArray<TSubclassOf<UVOneRequirementType>> RequirementList;

		//we asign tags to the skills from gaemplayAbilityDataAsset in BeginPlay, there is a function below that must be overrided in child class to specify
    	//how to get the tags from the specific data asset
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Competence Profile | Abilities Collection Tags")
	UVOneAbilitySet *GameplayAbilityDataAsset;
	
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Competence Profile | Skills Collection Tags")
	FGameplayTagContainer SkillsCollectionTags;

	//We asign lock or unlock value to the skills from SkillsCollectionTags in BeginPlay
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Competence Profile | Skill Locks Value")
	TMap<FGameplayTag, bool> SkillLocksValueMap;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Competence Profile | Skill Locks Value by default")
	bool bUnlockAllSkillsByDefault;
	
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Competence Profile | Unlocked Skill Tags")
	FGameplayTagContainer LockedSkillsCollectionTags;

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Competence Profile | Locked Skill Tags")
	FGameplayTagContainer UnlockedSkillsCollectionTags;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	
	UFUNCTION(BlueprintCallable, Category = "Competence Profile")
	bool ValidateRequirements();

	UFUNCTION(BlueprintCallable, Category = "Competence Profile | Skills")
	void UnlockSkill(FGameplayTag SkillTag);

	UFUNCTION(BlueprintCallable, Category = "Competence Profile | Skills")
	void LockSkill(FGameplayTag SkillTag);

	//Not inplemented in parent class since it depends on the DataAsset you asign to define the code for take the tags and asigne them to the skillCollectionTags
	UFUNCTION(BlueprintCallable, Category = "Competence Profile | Skills")
	void SetSkillTagsFromDataAsset();


	//After we asign the tags from data asset to the skillCollectionTags, we should add SkillTag to the SkillLocksValueMap, set them as false by default, then in gameplay we
	//can unlock or lock them again.
	UFUNCTION(BlueprintCallable, Category = "Competence Profile | Skills")
	void SetSkillLocksValueMapByDefault();
	
	
};
