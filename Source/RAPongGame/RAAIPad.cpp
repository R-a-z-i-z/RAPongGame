// Fill out your copyright notice in the Description page of Project Settings.


#include "RAAIPad.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
ARAAIPad::ARAAIPad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	StaticSceneMeshRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponentRoot"));
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	CollisionUBox = CreateDefaultSubobject<UBoxComponent>(TEXT("UBoxComponent"));

	CollisionUBox->SetSimulatePhysics(true);
	CollisionUBox->SetCollisionProfileName("AICollisionPad");
	CollisionUBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	SetRootComponent(CollisionUBox);
	StaticSceneMeshRoot->SetupAttachment(RootComponent);
	StaticMeshComponent->SetupAttachment(StaticSceneMeshRoot);

	StaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMeshComponent->SetCollisionProfileName(TEXT("IgnoreAll"));

}

// Called when the game starts or when spawned
void ARAAIPad::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARAAIPad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector CurrentLocation = GetActorLocation();
	FVector LocationBall = RABall->GetActorLocation();

	if (CurrentLocation.X < LocationBall.X)
	{
		CurrentLocation.X += 1 * Speed;
	}
	if(CurrentLocation.X > LocationBall.X)
	{
		CurrentLocation.X -= 1 * Speed;
	}
	SetActorLocation(CurrentLocation);

}

