// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "RAPlayerPad.generated.h"



UCLASS()
class RAPONGGAME_API ARAPlayerPad : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ARAPlayerPad();

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category = "RAPawn")
		USceneComponent* StaticSceneRoot;

	UPROPERTY(EditAnywhere,Category = "RAPawn")
		UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere,Category = "RAPawn")
	class UCameraComponent* CameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "RAPawn")
	class UBoxComponent* CollisionBox;

	class UFloatingPawnMovement* PlayerFloatingMovements;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	//players trajectory
	float MoveUpAmount = 0;

	virtual void MoveUp(float Amount);

};
