// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_SpeedControl.h"
#include "BaseDummyAIController.h"
#include "BaseDummyCharacterFixed.h"

void UBTService_SpeedControl::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	const auto AIController = Cast<ABaseDummyAIController>(OwnerComp.GetAIOwner());
	
	if (!AIController) return;
	
	const auto ControlledCharacter = Cast<ABaseDummyCharacterFixed>(AIController->GetPawn());
	if (!ControlledCharacter) return;
	
	switch (ControlledCharacter->GetBatteryStatus())
	{
	case EBatteryStatusFixed::EBS_Empty:
		break;
	case EBatteryStatusFixed::EBS_Low:
		ControlledCharacter->SetWalkSpeed();
		break;
	case EBatteryStatusFixed::EBS_Medium:
	case EBatteryStatusFixed::EBS_Full:
		ControlledCharacter->SetRunSpeed();
		break;
	}
}
