// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseDummyAIController.h"

void ABaseDummyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	LogFromMethod(FString("OnPossess"));
	
	if (ensureMsgf(BehaviorTree, TEXT("Behavior Tree is nullptr! Please assign BehaviorTree in your AI Controller.")))
	{
		LogFromMethod(FString("RunBehaviorTree"));
		RunBehaviorTree(BehaviorTree);
	}
}

void ABaseDummyAIController::LogFromMethod(FString message)
{
	UE_LOG(LogTemp, Display, TEXT("ABaseDummyAIController: %s"), *message);
}
