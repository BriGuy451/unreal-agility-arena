// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_TossCoin.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_TossCoin::UBTTask_TossCoin()
{
	NodeName = "Toss Coin";
}

EBTNodeResult::Type UBTTask_TossCoin::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	const auto BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (BlackboardComp == nullptr)
		return EBTNodeResult::Failed;
	
	const auto RandomNumber = FMath::RandRange(0.f, 1.f);
	BlackboardComp->SetValueAsBool(BlackboardKey.SelectedKeyName, RandomNumber < TrueProbability);
	
	return EBTNodeResult::Succeeded;
}
