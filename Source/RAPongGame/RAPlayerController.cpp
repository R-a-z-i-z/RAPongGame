	// Fill out your copyright notice in the Description page of Project Settings.


#include "RAPlayerController.h"
#include "RAHUD.h"


ARAPlayerController::ARAPlayerController()
{

}

void ARAPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
}

void ARAPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (WBP_HUD)
	{
		HUDObj = CreateWidget<URAHUD>(GetWorld(), WBP_HUD);
		HUDObj->AddToViewport();
	}
}
