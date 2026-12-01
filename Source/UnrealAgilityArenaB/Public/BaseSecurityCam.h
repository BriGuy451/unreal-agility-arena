// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BaseSecurityCam.generated.h"

class UAIPerceptionComponent;

UCLASS(Blueprintable)
class UNREALAGILITYARENAB_API ABaseSecurityCam : public APawn
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Security Cam", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* SupportMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Security Cam", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* CamMeshComponent;
	
public:
	ABaseSecurityCam();
	
};
