// Fill out your copyright notice in the Description page of Project Settings.
#include "RAPlayerPad.h"
#include "Components/InputComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include <Kismet/GameplayStatics.h>






// Sets default values
ARAPlayerPad::ARAPlayerPad()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneMeshComponentRoot"));
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	PlayerFloatingMovements = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("PlayerFloatingMovements"));


	CollisionBox->SetSimulatePhysics(true);

	CollisionBox->SetCollisionProfileName("BlockAllDynamic");
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionBox->SetEnableGravity(false);

	//CollisionBox->GetBodyInstance()->bLockXTranslation = false;
	CollisionBox->GetBodyInstance()->bLockXTranslation = false;
	CollisionBox->GetBodyInstance()->bLockYTranslation = true;
	CollisionBox->GetBodyInstance()->bLockZTranslation = true;

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	CollisionBox->GetBodyInstance()->bLockXRotation = true;
	CollisionBox->GetBodyInstance()->bLockYRotation = true;
	CollisionBox->GetBodyInstance()->bLockZRotation = true;
	

	SetRootComponent(CollisionBox);
	StaticSceneRoot->SetupAttachment(RootComponent);
	StaticMeshComponent->SetupAttachment(StaticSceneRoot);

	StaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMeshComponent->SetCollisionProfileName(TEXT("IgnoreAll"));


	
	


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
	PlayerFloatingMovements->AddInputVector(GetActorForwardVector() * Amount);
}

