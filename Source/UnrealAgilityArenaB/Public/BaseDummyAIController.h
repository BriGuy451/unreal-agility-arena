// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BaseDummyAIController.generated.h"

class UBehaviorTree;

/**
 * 
 */
UCLASS()
class UNREALAGILITYARENAB_API ABaseDummyAIController : public AAIController
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dummy AI Controller")
	TObjectPtr<UBehaviorTree> BehaviorTree;
	
	virtual void OnPossess(APawn* InPawn) override;
	
	UFUNCTION()
	void OnPawnDamaged(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);
	
private:
	void LogFromMethod(FString message);
};
