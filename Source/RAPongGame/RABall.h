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

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, Category = "BallSceneActor")
	 USceneComponent* StaticSceneRoot;

	UPROPERTY(EditAnywhere, Category = "BallStaticMeshActor")
	  UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BallUSphereActor")
	class USphereComponent* CollisionSphere;

	UPROPERTY(EditAnywhere, Category = "SpeedBallClass")
	float Speed = 10.0;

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
	int32 blueScore = 0;
	 int32 redScore = 0;


};
