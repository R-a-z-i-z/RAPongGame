// Fill out your copyright notice in the Description page of Project Settings.


#include "RABall.h"
#include "Components/TextBlock.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "RAPlayerController.h"

#include <string> 
#include "RAHUD.h"



// Sets default values
ARABall::ARABall()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	StaticSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRootComponent"));
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));

	/*
	projectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMove"));
	
	projectileMovement->ProjectileGravityScale = 0.0f;
	projectileMovement->InitialSpeed = 300.0f;
	projectileMovement->MaxSpeed = 600.f;
	projectileMovement -> bShouldBounce = true;
	projectileMovement->Bounciness = 1.1;
	projectileMovement->Friction = 0.f;
	*/
	//Arrowcompnent,get it working before and add last

	CollisionSphere->SetSimulatePhysics(true);
	CollisionSphere->SetCollisionProfileName("BlockAll");
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionSphere->SetEnableGravity(false);
	//projectilmovement component;
	SetRootComponent(CollisionSphere);
	StaticSceneRoot->SetupAttachment(RootComponent);
	StaticMeshComponent->SetupAttachment(StaticSceneRoot);

	//CollisionSphere->GetBodyInstance()->bLockXTranslation = false;
	//CollisionSphere->GetBodyInstance()->bLockYTranslation = false;
	//CollisionSphere->GetBodyInstance()->bLockZTranslation = true;
	//OnAHitActor
	OnActorBeginOverlap.AddDynamic(this, &ARABall::OnActorOverlapBegin);


}

// Called when the game starts or when spawned
void ARABall::BeginPlay()
{
	Super::BeginPlay();
	SpawnLocation = GetActorLocation();
	CurrentLocation = GetActorLocation();

	
}

// Called every frame
void ARABall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (XDirection)
	{
		CurrentLocation.X += Speed * DeltaTime;
	}
	else
	{
		CurrentLocation.X -= Speed * DeltaTime;
	}
	if (YDirection)
	{
		CurrentLocation.Y += Speed * DeltaTime;
	}
	else
	{
		CurrentLocation.Y -= Speed * DeltaTime;
	}
	SetActorLocation(CurrentLocation);

}
//use hit collision instead 
void ARABall::OnActorOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor->GetName().Contains("BP_RATopBottomWall"))
	{
		XDirection = !XDirection;
	}
	if (OtherActor->GetName().Contains("BP_RATopBottomWall2"))
	{
		XDirection = !XDirection;
	}
	if (OtherActor->GetName().Contains("BP_RAPlayerPad"))
	{
		YDirection = !YDirection;
	}
	if (OtherActor->GetName().Contains("BP_RAAIPad"))
	{
		YDirection = !YDirection;
	}
	//if (OtherActor->ActorHasTag("AI_Paddle"))
	//if (OtherComp->ComponentHasTag("AI_Paddle"))
	if (OtherActor->GetName().Contains("BP_PlayerWall"))
	{
		GEngine->AddOnScreenDebugMessage(2, 10.0f, FColor::Yellow, "AI Team scored!");
		CurrentLocation = SpawnLocation;
		XDirection = true;
		YDirection = true;
		yellowScore += 1;
		SetActorLocation(SpawnLocation);

	}
	if (OtherActor->GetName().Contains("BP_AI_Wall"))
	{
		GEngine->AddOnScreenDebugMessage(2, 10.0f, FColor::Green, "Player Team scored");
		CurrentLocation = SpawnLocation;
		XDirection = true;
		YDirection = true;
		greenScore += 1;
		SetActorLocation(SpawnLocation);
	}
	ARAPlayerController* playerController = Cast<ARAPlayerController>(GetWorld()->GetFirstPlayerController());
	FText GreenText = FText::FromString(FString::FromInt(greenScore));
	FText YellowText = FText::FromString(FString::FromInt(yellowScore));
	playerController->HUDObj->GreenScore->SetText(GreenText);
	playerController->HUDObj->YellowScore->SetText(YellowText);

}



