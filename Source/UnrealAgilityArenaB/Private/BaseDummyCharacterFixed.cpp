// Fill out your copyright notice in the Description page of Project Settings.

#include "UnrealAgilityArenaB/Public/BaseDummyCharacterFixed.h"
#include "UnrealAgilityArenaB/Public/BatteryStatusFixed.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ABaseDummyCharacterFixed::ABaseDummyCharacterFixed()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = .25f;

	bCanAffectNavigationGeneration = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -120.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	static ConstructorHelpers::FObjectFinder<USkeletalMesh>
	SkeletalMeshAsset(TEXT("/Game/Kaykit/PrototypeBits/Character/Dummy.Dummy"));

	if (SkeletalMeshAsset.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(SkeletalMeshAsset.Object);
	}

	GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);

	static ConstructorHelpers::FObjectFinder<UAnimBlueprint>
	AnimBlueprintAsset(TEXT("/Game/Kaykit/PrototypeBits/Character/ABP_Dummy.ABP_Dummy"));

	if (AnimBlueprintAsset.Succeeded())
	{
		GetMesh()->SetAnimClass(AnimBlueprintAsset.Object->GeneratedClass);
	}

	GetCapsuleComponent()->InitCapsuleSize(50.f, 120.f);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	GetCharacterMovement()->AvoidanceConsiderationRadius = 2000.f;
	GetCharacterMovement()->bUseRVOAvoidance = true;
}

// Called when the game starts or when spawned
void ABaseDummyCharacterFixed::BeginPlay()
{
	Super::BeginPlay();

	BatteryLevel = MaxBatteryLevel * FMath::RandRange(0.f, 1.f);
	OnBatteryStatusChanged.Broadcast(GetBatteryStatus());
}

// Called every frame
void ABaseDummyCharacterFixed::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const auto CurrentStatus = GetBatteryStatus();
	if (GetMovementComponent()->Velocity.Size() > .1f){
		BatteryLevel -= BatteryCostPerTick;
	} else {
		BatteryLevel += BatteryCostPerTick;
	}

	BatteryLevel = FMath::Clamp<float>(BatteryLevel, 0.f, MaxBatteryLevel);
	
	const auto BatteryPercentage = BatteryLevel / MaxBatteryLevel;
	FString DebugMsg = TEXT("Battery Percentage:") + FString::SanitizeFloat(BatteryPercentage);
	LogFromMethod(DebugMsg);
	
	const auto NewStatus = GetBatteryStatus();
	if (CurrentStatus != NewStatus)
	{
		OnBatteryStatusChanged.Broadcast(NewStatus);
	}
}

void ABaseDummyCharacterFixed::SetWalkSpeed()
{
	const auto Deviation = FMath::RandRange(-1.f * MovementRandomDeviation, MovementRandomDeviation);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed + Deviation;
}

void ABaseDummyCharacterFixed::SetRunSpeed()
{
	const auto Deviation = FMath::RandRange(-1.f * MovementRandomDeviation, MovementRandomDeviation);
	GetCharacterMovement()->MaxWalkSpeed = RunSpeed + MovementRandomDeviation;
}

EBatteryStatusFixed ABaseDummyCharacterFixed::GetBatteryStatus() const 
{
	const auto Value = BatteryLevel / MaxBatteryLevel;
		
	if (Value < .05f)
		return EBatteryStatusFixed::EBS_Empty;
	if (Value < .35f)
		return EBatteryStatusFixed::EBS_Low;
	if (Value < .95f)
		return EBatteryStatusFixed::EBS_Medium;
	
	return EBatteryStatusFixed::EBS_Full;
}

void ABaseDummyCharacterFixed::LogFromMethod(FString message)
{
	UE_LOG(LogTemp, Display, TEXT("ABaseDummyCharacterFixed: %s"), *message);
}
