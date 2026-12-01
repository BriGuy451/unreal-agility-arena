// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseDummyAIController.h"
#include "BehaviorTree/BlackboardComponent.h"

void ABaseDummyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	LogFromMethod(FString("OnPossess"));
	
	if (ensureMsgf(BehaviorTree, TEXT("Behavior Tree is nullptr! Please assign BehaviorTree in your AI Controller.")))
	{
		LogFromMethod(FString("RunBehaviorTree"));
		RunBehaviorTree(BehaviorTree);
	}
	
	GetPawn()->OnTakeAnyDamage.AddDynamic(this, &ABaseDummyAIController::OnPawnDamaged);
}

void ABaseDummyAIController::OnPawnDamaged(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	const auto BlackboardComp = GetBlackboardComponent();
	BlackboardComp->SetValueAsBool("IsHit", true);
	
	if (DamagedActor->Tags.Num() > 0)
		DamagedActor->Tags[0] = "Untagged";
}

void ABaseDummyAIController::LogFromMethod(FString message)
{
	UE_LOG(LogTemp, Display, TEXT("ABaseDummyAIController: %s"), *message);
}
