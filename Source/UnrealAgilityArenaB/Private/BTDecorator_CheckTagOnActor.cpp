// Fill out your copyright notice in the Description page of Project Settings.


#include "BTDecorator_CheckTagOnActor.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UBTDecorator_CheckTagOnActor::UBTDecorator_CheckTagOnActor() {}

bool UBTDecorator_CheckTagOnActor::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard == nullptr) return false;
	
	const AActor* Actor = Cast<AActor>(Blackboard->GetValue<UBlackboardKeyType_Object>(ActorToCheck.SelectedKeyName));
	
	return Actor != nullptr && Actor->ActorHasTag(TagName);
}

void UBTDecorator_CheckTagOnActor::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);
	
	const UBlackboardData* BBAsset = GetBlackboardAsset();
	if (ensure(BBAsset))
	{
		ActorToCheck.ResolveSelectedKey(*BBAsset);
	}
}
