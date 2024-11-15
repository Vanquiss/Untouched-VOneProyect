// Fill out your copyright notice in the Description page of Project Settings.


#include "VOneInteractionProfileComponent.h"


#include "GameFramework/GameplayMessageSubsystem.h"


// Sets default values for this component's properties
UVOneInteractionProfileComponent::UVOneInteractionProfileComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

bool UVOneInteractionProfileComponent::SendInteraction(FVOneInteractionTypeDefinition InteractionDefinition,
	FVOneConnectionTypeBuilder ConnectionTypeBuilder, FString CategoryFilter)
{

	if(InteractionDefinition.ActionTypeFragments.IsEmpty())
	{
		return false;
	};

	
	bool ConnectionSuccess = BuildConnection(ConnectionTypeBuilder,InteractionDefinition);

	if(ConnectionSuccess)
	{
		return true;
	}
	
	return false;
}

TArray<TSubclassOf<AVOneActionType>> UVOneInteractionProfileComponent::ProcessInterceptedInteraction(
	FVOneInteractionTypeDefinition InterceptedInteractionType)
{


	TArray<TSubclassOf<AVOneActionType>> InterceptedAllowedActions;


	
	InterceptedAllowedActions = IsInteractionAllowed(InterceptedInteractionType,InterceptedAllowedActions);
	
	FVOneActionContext ActionContext;
	ActionContext.InstigatorOwnerComponent = InterceptedInteractionType.SourceActor;
	ActionContext.TargetOwnerComponent = GetOwner();
	ActionContext.ContextData = InterceptedInteractionType.ActionContextData;
	
	if(InterceptedAllowedActions.Num()>0)
	{
		for (int i = 0; i < InterceptedAllowedActions.Num(); i++)
		{
			//Get the Reactions asociated to this action
			FVOneListOfReactions ReactionsToThisAction = InterceptedInteractionType.Action_ReactionListAllowed.FindRef(InterceptedAllowedActions[i]);
			ExecuteAllowedAction(InterceptedAllowedActions[i],ActionContext,InterceptedAllowedActions, ReactionsToThisAction);
		}
	}
	
	return InterceptedAllowedActions;
}

void UVOneInteractionProfileComponent::ReceiveInteractionCallback(FGameplayTag InChannel, const FVOneInteractionTypeDefinition& InInteractionMessage)
{
	SetInstigatorInsteractionType(InInteractionMessage);
	ProcessInterceptedInteraction(InInteractionMessage);
}



TArray<TSubclassOf<AVOneActionType>> UVOneInteractionProfileComponent::IsInteractionAllowed(FVOneInteractionTypeDefinition InteractionDefinition, TArray<TSubclassOf<AVOneActionType>> InterceptedAllowedActions)
{
	if(InteractionCategoryFilter != "NONE")
	{
		if(InteractionDefinition.InteractionCategory != InteractionCategoryFilter)
		{
			return InterceptedAllowedActions;
		}

		
		if(InteractionDefinition.ActionTypeFragments.Num() > 0)
		{
			int32 ActionsAllowedCounter = 0;
			for (int i = 0; i < InteractionDefinition.ActionTypeFragments.Num(); i++)
			{
				TSubclassOf<AVOneActionType> ActionType = InteractionDefinition.ActionTypeFragments[i];
				if(IsActionAllowed(ActionType))
				{
					InterceptedAllowedActions.Add(ActionType);
					ActionsAllowedCounter++;
				};
			}

			if(ActionsAllowedCounter>0)
			{
				return InterceptedAllowedActions;
			}
			
		}
	}else
	{

		
		if(InteractionDefinition.ActionTypeFragments.Num() > 0)
		{
			int32 ActionsAllowedCounter = 0;
			for (int i = 0; i < InteractionDefinition.ActionTypeFragments.Num(); i++)
			{
				TSubclassOf<AVOneActionType> ActionType = InteractionDefinition.ActionTypeFragments[i];
				if(IsActionAllowed(ActionType))
				{
					InterceptedAllowedActions.Add(ActionType);
					ActionsAllowedCounter++;
				};
			}

			if(ActionsAllowedCounter>0)
			{
				return InterceptedAllowedActions;
			}
			
		}
		return InterceptedAllowedActions;
	}
	
	return InterceptedAllowedActions;
	
	
}

bool UVOneInteractionProfileComponent::IsActionAllowed(TSubclassOf<AVOneActionType> ActionType)
{
	//@TODO: We should compare names not the entire class
	if(ActionsAllowedToInteract.Contains(ActionType))
	{
		
		return true;
	}
	
	return false;
}


bool UVOneInteractionProfileComponent::IsReactionAllowed(TSubclassOf<AVOneActionType> ActionType)
{
	//@TODO: We should compare names not the entire class
	if(ReactionsAllowed.Contains(ActionType))
	{
		return true;
	}
	
	return false;
}

AVOneActionType* UVOneInteractionProfileComponent::CreateActionTypeInstance(TSubclassOf<AVOneActionType> ActionType)
{
	return NewObject<AVOneActionType>(this, ActionType);
}

void UVOneInteractionProfileComponent::ExecuteAllowedAction(TSubclassOf<AVOneActionType> ActionType, FVOneActionContext ActionContext,  TArray<TSubclassOf<AVOneActionType>> InterceptedAllowedActions, FVOneListOfReactions ReactionsToThisAction)
{

	//GetDefault object cause to not be ebale to use sussystems, we should create a new instance of the action type.
	//ActionType.GetDefaultObject()->ExecuteAction(ActionContext);

	
	AVOneActionType* ActionInstance = CreateActionTypeInstance(ActionType);
	if (ActionInstance)
	{
		ActionInstance->ExecuteAction(ActionContext);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to create ActionInstance"));
	}
	
	//Storage the reactions that comes from the action and are in the allowed list.
	TArray<TSubclassOf<AVOneActionType>> ReactionsAllowedToSendBack;
	
	if(ReactionsToThisAction.Reactions.Num()>0)
	{
		
		for (int i = 0; i < ReactionsToThisAction.Reactions.Num(); i++)
		{
			TSubclassOf<AVOneActionType> ReactionType = ReactionsToThisAction.Reactions[i];
			if(ReactionType)
			{
				if(IsReactionAllowed(ReactionType))
				{
					ReactionsAllowedToSendBack.Add(ReactionType);
				}
			}
		}
	}
	
	FVOneListOfReactions ReactionListAllowed;
	ReactionListAllowed.Reactions = ReactionsAllowedToSendBack;
	ExecuteReactionsAsociatedToAction(ActionType, ActionContext,  ReactionListAllowed);
	
	//Cleans array
	InterceptedAllowedActions.Remove(ActionType);

	
	
}



void UVOneInteractionProfileComponent::ExecuteReactionsAsociatedToAction(TSubclassOf<AVOneActionType> ActionType, FVOneActionContext ActionContext, FVOneListOfReactions ReactionList)
{


	/*
	 * 1. Get the ID of the Action: This ID represents the group of reactions that are asociated to the action.
	 * 2. Get the Reaction Group ID of the Action:
	 * 3. Iterate the ReactionList and Execute each Reaction.
	 */
	
	if(ReactionList.Reactions.Num()>0)
	{
		TArray<TSubclassOf<AVOneActionType>> ReactionsToSendBack = ReactionList.Reactions;
	
		if(ReactionsToSendBack.Num()>0)
		{
			// We are sending back reactions, so Target from ActionContext is now the instigator in the new action context and instigator from action context is now the target.
			FVOneActionContext NewActionContext;
			NewActionContext.InstigatorOwnerComponent = ActionContext.TargetOwnerComponent;
			NewActionContext.TargetOwnerComponent = ActionContext.InstigatorOwnerComponent;

			//Define interaction type for the reaction
			FVOneInteractionTypeDefinition NewActionContextInteractionType;
			NewActionContextInteractionType.InteractionName = "Reaction";
			NewActionContextInteractionType.InteractionCategory = "Reaction";
			NewActionContextInteractionType.SourceActor = NewActionContext.InstigatorOwnerComponent;
			NewActionContextInteractionType.TargetActor = NewActionContext.TargetOwnerComponent;
			NewActionContextInteractionType.ActionTypeFragments = ReactionsToSendBack;

			FVOneConnectionTypeBuilder NewConnectionTypeBuilder;
			NewConnectionTypeBuilder.ConnectionType = EVOneConnectionType::Interface;
			NewConnectionTypeBuilder.InstigatorActor = NewActionContext.InstigatorOwnerComponent;
			NewConnectionTypeBuilder.TargetActor = NewActionContext.TargetOwnerComponent;
			
			SendInteraction(NewActionContextInteractionType,NewConnectionTypeBuilder,"NONE");
		}
	}
}




void UVOneInteractionProfileComponent::Interaction(FVOneInteractionTypeDefinition InteractionTypeDefinition)
{
	SetInstigatorInsteractionType(InteractionTypeDefinition);
	
	ProcessInterceptedInteraction(InteractionTypeDefinition);
}

void UVOneInteractionProfileComponent::SetInstigatorInsteractionType(
	FVOneInteractionTypeDefinition InteractionTypeDefinition)
{
	//@TODO: VALIDATE INTERACTION TYPE
	InstigatorInteractionType = InteractionTypeDefinition;
}

// Called when the game starts
void UVOneInteractionProfileComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);
	
	 // You will need to assign this value as appropriate for your code
	FGameplayMessageListenerHandle ListenerHandle = MessageSubsystem.RegisterListener(InteractionChannelTag, this, &UVOneInteractionProfileComponent::ReceiveInteractionCallback);
	

}


// Called every frame
void UVOneInteractionProfileComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

