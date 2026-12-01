// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_BatteryCheck.h"
#include "BaseDummyCharacterFixed.h"
#include "BaseDummyAIController.h"
#include "BatteryStatusFixed.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_BatteryCheck::UBTService_BatteryCheck()
{
	bCreateNodeInstance = true;
	bNotifyBecomeRelevant = true;
	bNotifyCeaseRelevant = true;
	bNotifyTick = false;
}

void UBTService_BatteryCheck::OnBatteryStatusChange(EBatteryStatusFixed NewBatteryStatus)
{
	switch (NewBatteryStatus)
	{
	case EBatteryStatusFixed::EBS_Empty:
		BlackboardComponent->SetValueAsBool(IsBatteryDepletedKey.SelectedKeyName, true);
		break;
	case EBatteryStatusFixed::EBS_Low:
		BlackboardComponent->SetValueAsBool(IsLowOnBatteryKey.SelectedKeyName, true);
		BlackboardComponent->SetValueAsBool(IsBatteryDepletedKey.SelectedKeyName, false);
		break;
	case EBatteryStatusFixed::EBS_Medium:
		break;
	case EBatteryStatusFixed::EBS_Full:
		BlackboardComponent->SetValueAsBool(IsLowOnBatteryKey.SelectedKeyName, false);
		break;
	}
}

void UBTService_BatteryCheck::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	
	BlackboardComponent = OwnerComp.GetBlackboardComponent();
	
	const ABaseDummyAIController* AIController = Cast<ABaseDummyAIController>(OwnerComp.GetAIOwner());
	if (!AIController) return;
	
	APawn* ControlledPawn = AIController->GetPawn();
	if (!ControlledPawn) return;
	
	ControlledCharacter = Cast<ABaseDummyCharacterFixed>(ControlledPawn);
	if (!ControlledCharacter) return;
	
	ControlledCharacter->OnBatteryStatusChanged.AddDynamic(this, &UBTService_BatteryCheck::OnBatteryStatusChange);	
}

void UBTService_BatteryCheck::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnCeaseRelevant(OwnerComp, NodeMemory);
	
	ControlledCharacter->OnBatteryStatusChanged.RemoveDynamic(this, &UBTService_BatteryCheck::OnBatteryStatusChange);	
}
