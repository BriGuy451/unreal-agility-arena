// Fill out your copyright notice in the Description page of Project Settings.


#include "BatteryIndicatorComponent.h"
#include "BaseDummyCharacterFixed.h"

UBatteryIndicatorComponent::UBatteryIndicatorComponent()
{
	bCanEverAffectNavigation = false;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> StaticMeshAsset(TEXT("/Game/_GENERATED/MarcoSecchi/SM_HeadLight.SM_HeadLight"));
	
	if (StaticMeshAsset.Succeeded())
	{
		UStaticMeshComponent::SetStaticMesh(StaticMeshAsset.Object);
	}
}

void UBatteryIndicatorComponent::BeginPlay()
{
	Super::BeginPlay();
	
	ABaseDummyCharacterFixed* Owner = Cast<ABaseDummyCharacterFixed>(GetOwner());
	if (Owner == nullptr)
		return;
	
	AttachToComponent(Owner->GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, "helmet");
	
	DynamicMaterialInstance = this->CreateDynamicMaterialInstance(1, GetMaterial(1));
	
	Owner->OnBatteryStatusChanged.AddDynamic(this, &UBatteryIndicatorComponent::OnBatteryStatusChange);
}

void UBatteryIndicatorComponent::OnBatteryStatusChange(EBatteryStatusFixed NewBatteryStatus)
{
	const auto BatteryValue = StaticCast<float>(NewBatteryStatus);
	const auto Intensity = (BatteryValue - 1.f) * 25.f;
	DynamicMaterialInstance->SetScalarParameterValue(FName("Intensity"), Intensity);
}
