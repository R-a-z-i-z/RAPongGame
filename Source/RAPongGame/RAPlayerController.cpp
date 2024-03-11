	// Fill out your copyright notice in the Description page of Project Settings.


#include "RAPlayerController.h"
#include "RAHUD.h"


void ARAPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (WBP_HUD)
	{
		HUDObj = CreateWidget<URAHUD>(GetWorld(), WBP_HUD);
		HUDObj->AddToViewport();
	}
}
