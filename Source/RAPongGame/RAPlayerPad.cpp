// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/InputComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include <Kismet/GameplayStatics.h>
#include "Components/BoxComponent.h"
#include "RAPlayerPad.h"



// Sets default values
ARAPlayerPad::ARAPlayerPad()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneMeshComponentRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneMeshComponentRoot"));
	  StaticMeshComponentl = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	       CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
		      CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));


		   CollisionBox->SetSimulatePhysics(true);
		   CollisionBox->SetCollisionProfileName("Player");
		   CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

		   SetRootComponent(CollisionBox);
		   StaticMeshComponentl->SetupAttachment(RootComponent);
		   StaticMeshComponentl->SetupAttachment(StaticMeshComponentl);

		   StaticMeshComponentl->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		   StaticMeshComponentl->SetCollisionProfileName(TEXT("IgnoreAll"));


}

// Called when the game starts or when spawned
void ARAPlayerPad::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARAPlayerPad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ARAPlayerPad::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if(PlayerInputComponent != nullptr)
	{
		PlayerInputComponent->BindAxis("MoveUp", this, &ARAPlayerPad::MoveUp);
	}


}

void ARAPlayerPad::MoveUp(float Amount)
{
	PlayerFlaotingMovements->AddInputVector(GetActorForwardVector() * Amount);
}

