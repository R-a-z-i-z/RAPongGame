// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RABall.generated.h"

UCLASS()
class RAPONGGAME_API ARABall : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARABall();

	//UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Actor")
	//class UProjectileMovementComponent* projectileMovement;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Actor")
	USceneComponent* StaticSceneRoot;

	UPROPERTY(EditAnywhere, Category = "Actor")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actor")
	class USphereComponent* CollisionSphere;

	UPROPERTY(EditAnywhere, Category = "Actor")
	float Speed = 5.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnActorOverlapBegin(AActor* OverlappedActor, AActor* OtherActor);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	FVector SpawnLocation;
	FVector CurrentLocation;
	bool XDirection = true;
	bool YDirection = true;
	int32 greenScore = 0;
	int32 yellowScore = 0;


};