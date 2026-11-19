// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseNoiseEmitter.generated.h"

class UAIPerceptionStimuliSourceComponent;
class UStateTreeComponent;

UCLASS(Blueprintable)
class UNREALAGILITYARENAB_API ABaseNoiseEmitter : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dummy Target", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* BaseMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dummy Target", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* DummyMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dummy Target", meta=(AllowPrivateAccess="true"))
	UAIPerceptionStimuliSourceComponent* PerceptionStimuliSourceComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dummy Target", meta=(AllowPrivateAccess="true"))
	UStateTreeComponent* StateTreeComponent;

public:
	// Sets default values for this actor's properties
	ABaseNoiseEmitter();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Generation")
	float MaxNoiseRange = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Generation")
	float NoiseRangeRandomDeviation = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Generation")
	FName NoiseTag = "EmitterNoise";
	
	UFUNCTION(BlueprintCallable)
	void EmitNoise();

};
