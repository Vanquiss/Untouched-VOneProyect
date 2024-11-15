// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneAbilitySet.h"


#include "AbilitySystem/Abilities/LyraGameplayAbility.h"
#include "AbilitySystem/LyraAbilitySystemComponent.h"
#include "LyraLogChannels.h"




void UVOneAbilitySet::GiveToAbilitySystem(ULyraAbilitySystemComponent* LyraASC, FGameplayTag AbilityInputTag,
                                          UObject* SourceObject) 
{
	check(LyraASC);

	// if (!LyraASC->IsOwnerActorAuthoritative())
	// {
	// 	// Must be authoritative to give or take ability sets.
	// 	return;
	// }
	//
	for (auto Ability: GrantedGameplayAbilities)
	{
		if(Ability.InputTag == AbilityInputTag)
		{
			const FVOneAbilitySet_GameplayAbility& AbilityToGrant = Ability;
			
			if (!IsValid(AbilityToGrant.Ability))
			{
				UE_LOG(LogLyra, Error, TEXT("Ability in AbilitySet is invalid!"));
				break;;
			}

			ULyraGameplayAbility* AbilityCDO = AbilityToGrant.Ability->GetDefaultObject<ULyraGameplayAbility>();

			FGameplayAbilitySpec AbilitySpec(AbilityCDO, AbilityToGrant.AbilityLevel);
			AbilitySpec.SourceObject = SourceObject;
			AbilitySpec.DynamicAbilityTags.AddTag(AbilityToGrant.InputTag);

			const FGameplayAbilitySpecHandle& AbilitySpecHandle = LyraASC->GiveAbility(AbilitySpec);
			
			
		
			
			if (AbilitySpecHandle.IsValid())
			{
				AbilitySpecHandlesMap.Add(AbilityInputTag,AbilitySpecHandle);
				
			}
		}
	
	};
	
	
}

void UVOneAbilitySet::RemoveFromAbilitySystem(ULyraAbilitySystemComponent* LyraASC, FGameplayTag AbilityInputTag,
	UObject* SourceObject)
{
	check(LyraASC);

	// if (!LyraASC->IsOwnerActorAuthoritative())
	// {
	// 	// Must be authoritative to give or take ability sets.
	// 	return;
	// }
	//
	for (auto Ability: GrantedGameplayAbilities)
	{
		if(Ability.InputTag == AbilityInputTag)
		{
			
			if (AbilitySpecHandlesMap.Find(AbilityInputTag))
			{
				LyraASC->ClearAbility(*AbilitySpecHandlesMap.Find(AbilityInputTag));
				AbilitySpecHandlesMap.Remove(AbilityInputTag);
				
			}

		}
	};
}

