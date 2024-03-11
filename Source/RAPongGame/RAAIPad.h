// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RABall.h"
#include "RAAIPad.generated.h"


UCLASS()
class RAPONGGAME_API ARAAIPad : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARAAIPad();

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, Category ="SceneComponentRoot")
	USceneComponent* StaticSceneMeshRoot;

	UPROPERTY(EditAnywhere , Category = "StaticMeshComponent")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "CollisionUBox")
	class UBoxComponent* CollisionUBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RABall")
	ARABall* RABall;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float Speed = 2.0;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
