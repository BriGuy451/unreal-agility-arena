// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BatteryStatusFixed.h"
#include "BaseDummyCharacterFixed.generated.h"

UCLASS()
class UNREALAGILITYARENAB_API ABaseDummyCharacterFixed : public ACharacter
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy Character")
	float MaxBatteryLevel = 100.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy Character")
	float BatteryCostPerTick = 5.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy Character")
	float BatteryRechargePerTick = 1.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy Character")
	float RunSpeed = 650.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy Character")
	float WalkSpeed = 500.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy Character")
	float MovementRandomDeviation = 5.f;

	// Sets default values for this character's properties
	ABaseDummyCharacterFixed();

protected:
	UPROPERTY()
	float BatteryLevel;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBatteryStatusChanged, EBatteryStatusFixed, NewBatteryStatus);
	
	UPROPERTY(BlueprintAssignable, Category = "Dummy Character")
	FOnBatteryStatusChanged OnBatteryStatusChanged;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Dummy Character")
	void SetWalkSpeed();
	
	UFUNCTION(BlueprintCallable, Category = "Dummy Character")
	void SetRunSpeed();
	
	UFUNCTION(BlueprintCallable, BlueprintGetter, Category = "Dummy Character")
	EBatteryStatusFixed GetBatteryStatus() const;
	
private:
	void LogFromMethod(FString message);
};
