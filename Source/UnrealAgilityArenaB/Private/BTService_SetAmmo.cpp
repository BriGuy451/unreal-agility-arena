// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_SetAmmo.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_SetAmmo::UBTService_SetAmmo()
{
	NodeName = "Set Ammo";
	bCreateNodeInstance = true;
	bNotifyBecomeRelevant = true;
	bNotifyTick = false;
}

void UBTService_SetAmmo::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (BlackboardComp == nullptr) return;
	
	BlackboardComp->SetValueAsBool(NeedsReload.SelectedKeyName, bKeyValue);
}
