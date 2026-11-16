// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseTarget.generated.h"

class UStaticMeshComponent;

UCLASS()
class UNREALAGILITYARENAB_API ABaseTarget : public AActor
{
	GENERATED_BODY()

public:
	ABaseTarget();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile", meta=(AllowPrivateAccess = "true"))
	UStaticMeshComponent* MeshComponent;
	
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	
public:
};
