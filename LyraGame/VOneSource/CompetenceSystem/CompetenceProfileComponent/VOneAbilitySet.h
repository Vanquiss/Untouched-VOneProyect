// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "ActiveGameplayEffectHandle.h"
#include "Engine/DataAsset.h"
#include "AttributeSet.h"
#include "VOneAbilitySet.generated.h"





class UAttributeSet;
class UGameplayEffect;
class ULyraAbilitySystemComponent;
class ULyraGameplayAbility;
class UObject;
/**
 * FVOneAbilitySet_GameplayAbility
 *
 *	Data used by the ability set to grant gameplay abilities.
 */

USTRUCT(BlueprintType)
struct FVOneAbilitySet_GameplayAbility
{
	GENERATED_BODY()

public:

	// Gameplay ability to grant.
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULyraGameplayAbility> Ability = nullptr;

	// Level of ability to grant.
	UPROPERTY(EditAnywhere)
	int32 AbilityLevel = 1;

	// Tag used to process input for the ability.
	UPROPERTY(EditAnywhere, Meta = (Categories = "InputTag"))
	FGameplayTag InputTag;
	
};




/**
 * FLyraAbilitySet_GameplayEffect
 *
 *	Data used by the ability set to grant gameplay effects.
 */
USTRUCT(BlueprintType)
struct FVOneAbilitySet_GameplayEffect
{
	GENERATED_BODY()

public:

	// Gameplay effect to grant.
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GameplayEffect = nullptr;

	// Level of gameplay effect to grant.
	UPROPERTY(EditDefaultsOnly)
	float EffectLevel = 1.0f;
};


/**
 * FLyraAbilitySet_AttributeSet
 *
 *	Data used by the ability set to grant attribute sets.
 */
USTRUCT(BlueprintType)
struct FVOneAbilitySet_AttributeSet
{
	GENERATED_BODY()

public:
	// Gameplay effect to grant.
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAttributeSet> AttributeSet;

};


/**
 * FLyraAbilitySet_GrantedHandles
 *
 *	Data used to store handles to what has been granted by the ability set.
 */
// USTRUCT(BlueprintType)
// struct FVOneAbilitySet_GrantedHandles
// {
// 	GENERATED_BODY()
//
// public:
//
// 	void AddAbilitySpecHandle(FGameplayTag AbilityInputTag, const FGameplayAbilitySpecHandle& Handle) const;
// 	void RemoveAbilitySpecHandle(FGameplayTag AbilityInputTag) const;
// 	void AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle);
// 	void AddAttributeSet(UAttributeSet* Set);
//
// 	//Removes Everything that was granted by the ability set
// 	void TakeFromAbilitySystem(ULyraAbilitySystemComponent* LyraASC);
//
// public:
//
// 	// Handles to the granted abilities.
// 	UPROPERTY()
//
//
// 	// Handles to the granted gameplay effects.
// 	UPROPERTY()
// 	TArray<FActiveGameplayEffectHandle> GameplayEffectHandles;
//
// 	// Pointers to the granted attribute sets
// 	UPROPERTY()
// 	TArray<TObjectPtr<UAttributeSet>> GrantedAttributeSets;
// };
//





/**
 * 
 */
UCLASS(Blueprintable, BlueprintType,Category = "VOneAbilitySet")
class LYRAGAME_API UVOneAbilitySet : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	
	// Grants the ability set to the specified ability system component.
	// The returned handles can be used later to take away anything that was granted.
	UFUNCTION(Blueprintable, BlueprintCallable,Category = "VOneAbilitySet")
	void GiveToAbilitySystem(ULyraAbilitySystemComponent* LyraASC, FGameplayTag AbilityInputTag, UObject* SourceObject = nullptr);

	UFUNCTION(Blueprintable, BlueprintCallable,Category = "VOneAbilitySet")
	void RemoveFromAbilitySystem(ULyraAbilitySystemComponent* LyraASC, FGameplayTag AbilityInputTag, UObject* SourceObject = nullptr);

	
	// Gameplay abilities to grant when this ability set is granted.
	UPROPERTY(EditInstanceOnly, Category = "Gameplay Abilities", meta=(TitleProperty=Ability))
	TArray<FVOneAbilitySet_GameplayAbility> GrantedGameplayAbilities;

	// Gameplay effects to grant when this ability set is granted.
	UPROPERTY(EditInstanceOnly, Category = "Gameplay Effects", meta=(TitleProperty=GameplayEffect))
	TArray<FVOneAbilitySet_GameplayEffect> GrantedGameplayEffects;

	// Attribute sets to grant when this ability set is granted.
	UPROPERTY(EditDefaultsOnly, Category = "Attribute Sets", meta=(TitleProperty=AttributeSet))
	TArray<FVOneAbilitySet_AttributeSet> GrantedAttributes;

	//FVOneAbilitySet_GrantedHandles GrantedHandles;
	TMap<FGameplayTag,FGameplayAbilitySpecHandle> AbilitySpecHandlesMap;

	
	
};
