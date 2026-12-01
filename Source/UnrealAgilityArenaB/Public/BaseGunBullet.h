// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseGunBullet.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable)
class UNREALAGILITYARENAB_API ABaseGunBullet : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleDefaultsOnly, Category="Projectile")
	USphereComponent* CollisionComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Projectile", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* MeshComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Projectile", meta=(AllowPrivateAccess="true"))
	UProjectileMovementComponent* ProjectileMovementComponent;
	
public:
	// Sets default values for this actor's properties
	ABaseGunBullet();
	
	USphereComponent* GetCollision() const {return CollisionComponent;}
	
	UProjectileMovementComponent* GetProjectileMovement() const {return ProjectileMovementComponent;}
	
	UStaticMeshComponent* GetMesh() const {return MeshComponent;}

protected:
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:
	
};
