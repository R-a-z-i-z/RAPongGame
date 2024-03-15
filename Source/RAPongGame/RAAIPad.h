// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "RABall.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RAAIPad.generated.h"


UCLASS()
class RAPONGGAME_API ARAAIPad : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARAAIPad();

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, Category ="RAActor")
	USceneComponent* StaticSceneRoot;

	UPROPERTY(EditAnywhere , Category = "RAActor")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "RAActor")
	class UBoxComponent* CollisionBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RAActor")
	ARABall* RABall;

	UPROPERTY(EditAnywhere, BlueprintReadWrite ,Category = "RAActor")
	float Speed = 5.0;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
