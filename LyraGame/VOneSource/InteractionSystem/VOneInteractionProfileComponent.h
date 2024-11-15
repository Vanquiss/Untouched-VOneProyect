// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VOneInteract.h"
#include "VOneInteractionCoreComponent.h"
#include "VOneInteractionProfileComponent.generated.h"






UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LYRAGAME_API UVOneInteractionProfileComponent : public UVOneInteractionCoreComponent, public IVOneInteract
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FName ProfileName;

	UPROPERTY(BlueprintReadWrite, EditInstanceOnly,Category = Interaction)
	FString ProfileType;

	UPROPERTY(BlueprintReadWrite, EditInstanceOnly,Category = Interaction)
	int32 ProfileID;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	TArray<TSubclassOf<AVOneActionType>> ActionsAllowedToInteract;

	//Asigne a group ID to a reaction, then we use these IDs to create groups (lists) of Reactions, Actions olso have these IDs, this way we asigne a group of Reaction
	//to a single Action. 
	// UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	// TMap<TSubclassOf<AVOneActionType>, FVOneListOfReactions> Action_ReactionList;


	//We define all reaactions allowed to be sended, each action received has asigned by instigator a group of reactions that are allowed to be executed.
	//This is not perfect since Actions should not know about the reaction that they can trigger, but for now we will use this approach.
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	TArray<TSubclassOf<AVOneActionType>> ReactionsAllowed;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FString InteractionCategoryFilter = "NONE";

	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction, meta=(EditCondition="Filter By Action Categories Asigned"))
	bool FilterByActionCategorie = false;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FVOneInteractionTypeDefinition InstigatorInteractionType;
	
	UPROPERTY(BlueprintReadWrite,EditInstanceOnly, Category = Interaction)
	FGameplayTag InteractionChannelTag;

	//This is a Temp array that storage the current actions that came from a interaction petition and are allowed to be executed.

public:
	// Sets default values for this component's properties
	UVOneInteractionProfileComponent();


	//Instigator Execute This function
	UFUNCTION(BlueprintCallable)
	bool SendInteraction(FVOneInteractionTypeDefinition InteractionDefinition, FVOneConnectionTypeBuilder ConnectionTypeBuilder, FString CategoryFilter);


	//Target Execute These functions as response, all functions that intercept the interaction message must set the interactionType Message
	//To InstigatorInteractionType variable.trough SetInstigatorInsteractionType function
	//Then the instigatorInteractionType must be processed by ProcessInterceptedInteraction.
	//This will check and stablish if the interaction and the actions that define it, are allowed.
	//Then we can execute each allowed action in corresponding order (Order Filters should be implemented).

	UFUNCTION(BlueprintCallable)
	TArray<TSubclassOf<AVOneActionType>> ProcessInterceptedInteraction(FVOneInteractionTypeDefinition InterceptedInteractionType);
	
	//Called when GameplayMessageTags Listen to a Interaction message.
	UFUNCTION(BlueprintCallable)
	void ReceiveInteractionCallback(FGameplayTag InChannel, const FVOneInteractionTypeDefinition& InInteractionMessage);

	UFUNCTION(BlueprintCallable)
	void ExecuteReactionsAsociatedToAction(TSubclassOf<AVOneActionType> ActionType, FVOneActionContext ActionContext, FVOneListOfReactions ReactionsToThisAction);
	
	UFUNCTION(BlueprintCallable)
	TArray<TSubclassOf<AVOneActionType>> IsInteractionAllowed(FVOneInteractionTypeDefinition InteractionDefinition,  TArray<TSubclassOf<AVOneActionType>> InterceptedAllowedActions);

	UFUNCTION(BlueprintCallable)
	bool IsActionAllowed(TSubclassOf<AVOneActionType> ActionType);
	
	UFUNCTION(BlueprintCallable)
	bool IsReactionAllowed(TSubclassOf<AVOneActionType> ActionType);

	UFUNCTION(BlueprintCallable)
	AVOneActionType* CreateActionTypeInstance(TSubclassOf<AVOneActionType> ActionType);
	
	UFUNCTION(BlueprintCallable)
	void ExecuteAllowedAction(TSubclassOf<AVOneActionType> ActionType, FVOneActionContext ActionContext,  TArray<TSubclassOf<AVOneActionType>> InterceptedAllowedActions, FVOneListOfReactions ReactionsToThisAction);

	//Calles when we receive an interaction by interface
	// IVOneInteract interface~~
	virtual void Interaction(FVOneInteractionTypeDefinition InteractionTypeDefinition) override;
	// END of IVOneInteract interface~~

private:
	UFUNCTION(BlueprintCallable)
	void SetInstigatorInsteractionType(FVOneInteractionTypeDefinition InteractionTypeDefinition);
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
