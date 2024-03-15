// Fill out your copyright notice in the Description page of Project Settings.


#include "RAAIPad.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
ARAAIPad::ARAAIPad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    StaticSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponentRoot"));
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("UBoxComponent"));

	CollisionBox->SetSimulatePhysics(false);
    CollisionBox->SetCollisionProfileName("BlockAll");
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    CollisionBox->SetEnableGravity(false);
    
    CollisionBox->GetBodyInstance()->bLockXTranslation = false;
    CollisionBox->GetBodyInstance()->bLockYTranslation = true;
    CollisionBox->GetBodyInstance()->bLockZTranslation = true;

    SetRootComponent(CollisionBox);
    StaticSceneRoot->SetupAttachment(RootComponent);
    StaticMeshComponent->SetupAttachment(StaticSceneRoot);

    StaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    StaticMeshComponent->SetCollisionProfileName(TEXT("IgnoreAll"));
    /*
    CollisionBox->GetBodyInstance()->bLockXRotation = true;
    CollisionBox->GetBodyInstance()->bLockYRotation = true;
    CollisionBox->GetBodyInstance()->bLockZRotation = true;
    */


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

    // Check if the RABall reference is valid

    
    FVector CurrentLocation = GetActorLocation();
    FVector LocationBall = RABall->GetActorLocation();

    if (CurrentLocation.X < LocationBall.X)
    {
        CurrentLocation.X += 1 * Speed;
    }
    if (CurrentLocation.X > LocationBall.X)
    {
        CurrentLocation.X -= 1 * Speed;
    }
    SetActorLocation(CurrentLocation);

}

