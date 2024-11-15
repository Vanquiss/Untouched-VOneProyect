// Fill out your copyright notice in the Description page of Project Settings.


#include "AVOneCompetenceProfile.h"


// Sets default values for this component's properties
AVOneCompetenceProfile::AVOneCompetenceProfile()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.


	// ...
}


// Called when the game starts
void AVOneCompetenceProfile::BeginPlay()
{
	Super::BeginPlay();

	// ...

	//we asign tags to the skills from gaemplayAbilityDataAsset in BeginPlay


}


bool AVOneCompetenceProfile::ValidateRequirements()
{
	for (TSubclassOf<UVOneRequirementType> RequirementClass : RequirementList)
	{
		if (RequirementClass)
		{
			UVOneRequirementType* RequirementInstance = Cast<UVOneRequirementType>(RequirementClass->GetDefaultObject());
			if (RequirementInstance && RequirementInstance->GetClass()->ImplementsInterface(UVOneRequirementInterface::StaticClass()))
			{
				IVOneRequirementInterface::Execute_CheckRequirements(RequirementInstance);
			}
		}else
		{
			return false;
		}
	}

	return true;
	
}

void AVOneCompetenceProfile::UnlockSkill(FGameplayTag SkillTag)
{
	if (SkillLocksValueMap.Contains(SkillTag))
	{
		SkillLocksValueMap[SkillTag] = false;
		
		//remove the tag from the locked collection
		if(LockedSkillsCollectionTags.HasTag(SkillTag))
		{
			LockedSkillsCollectionTags.RemoveTag(SkillTag);
		}
	}
}

void AVOneCompetenceProfile::LockSkill(FGameplayTag SkillTag)
{
	if (SkillLocksValueMap.Contains(SkillTag))
	{
		
		SkillLocksValueMap[SkillTag] = true;
		LockedSkillsCollectionTags.AddTag(SkillTag);

		//remove the tag from the unlocked collection
		if(UnlockedSkillsCollectionTags.HasTag(SkillTag))
		{
			UnlockedSkillsCollectionTags.RemoveTag(SkillTag);
		}
		
	}
	
}

void AVOneCompetenceProfile::SetSkillTagsFromDataAsset()
{
}

void AVOneCompetenceProfile::SetSkillLocksValueMapByDefault()
{
	for (auto SkillTag :SkillsCollectionTags )
	{
		SkillLocksValueMap.Add(SkillTag, bUnlockAllSkillsByDefault);

		
		if(bUnlockAllSkillsByDefault)
		{
			UnlockedSkillsCollectionTags.AddTag(SkillTag);

			//If the skill is unlocked, remove it from the locked collection
			if(LockedSkillsCollectionTags.HasTag(SkillTag))
			{
				LockedSkillsCollectionTags.RemoveTag(SkillTag);
			}
			
		}else
		{
			LockedSkillsCollectionTags.AddTag(SkillTag);
			
			//If the skill is unlocked, remove it from the locked collection
			if(UnlockedSkillsCollectionTags.HasTag(SkillTag))
			{
				UnlockedSkillsCollectionTags.RemoveTag(SkillTag);
			}
		}

	}
	
}

