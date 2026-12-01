// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_FindRandomLocation.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

EBTNodeResult::Type UBTTask_FindRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	const auto BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (BlackboardComp == nullptr)
	{
		LogFromMethod("Failed to find Blackboard Component");
		return EBTNodeResult::Failed;
	}
	
	TArray<AActor*> TargetList;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), TargetTag, TargetList);
	
	if (TargetList.Num() == 0)
	{
		LogFromMethod("Failed, TargetList is empty");
		return EBTNodeResult::Failed;
	}
	
	const auto RandomTarget = TargetList[FMath::RandRange(0, TargetList.Num() - 1)];
	BlackboardComp->SetValueAsVector(BlackboardKey.SelectedKeyName, RandomTarget->GetActorLocation());
	
	FString DebugMsg = TEXT("Succeed, Random Target: ") + RandomTarget->GetActorLocation().ToString();
	LogFromMethod(DebugMsg);
	
	return EBTNodeResult::Succeeded;
}

void UBTTask_FindRandomLocation::LogFromMethod(FString message)
{
	UE_LOG(LogTemp, Log, TEXT("UBTTask_FindRandomLocation: %s"), *message);
}
