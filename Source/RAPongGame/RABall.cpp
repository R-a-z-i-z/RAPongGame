// Fill out your copyright notice in the Description page of Project Settings.


#include "RABall.h"
#include "Components/TextBlock.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "RAPlayerController.h"
#include "RAHUD.h"



// Sets default values
ARABall::ARABall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	StaticSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRootComponent"));
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	

	CollisionSphere->SetSimulatePhysics(true);
	CollisionSphere->SetCollisionProfileName("BallClass");
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	SetRootComponent(CollisionSphere);
	StaticSceneRoot->SetupAttachment(RootComponent);
	StaticMeshComponent->SetupAttachment(StaticSceneRoot);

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
		CurrentLocation.X += Speed * DeltaTime;
	}
	else
	{
		CurrentLocation.Y -= Speed * DeltaTime;
	}

}

void ARABall::OnActorOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor->GetName().Contains("BP_Wall"))
	{
		XDirection = !XDirection;
	}
	if (OtherActor->GetName().Contains("BP_Player")) 
	{
		YDirection = !YDirection;
	}
	if (OtherActor->GetName().Contains("BP_Blue"))
	{
		GEngine->AddOnScreenDebugMessage(2, 10.f, FColor::Red, "Red Team scored!");
		CurrentLocation = SpawnLocation;
		XDirection = true;
		YDirection = true;
		redScore += 1;
		SetActorLocation(SpawnLocation);

	}
	if (OtherActor->GetName().Contains("BP_Red")) 
	{
		GEngine->AddOnScreenDebugMessage(2, 10.f, FColor::Blue, "Blue Team scored");
		CurrentLocation = SpawnLocation;
		XDirection = true;
		YDirection = true;
		blueScore += 1;
		SetActorLocation(SpawnLocation);
	}
	ARAPlayerController* playerController = Cast<ARAPlayerController>(GetWorld()->GetFirstPlayerController());
	FText BlueText = FText::FromString(FString::FromInt(blueScore));
	FText RedScore = FText::FromString(FString::FromInt(redScore));
	playerController->HUDObj->BlueScore->SetText(BlueText);
	playerController->HUDObj->RedScore->SetText(RedScore);

}



