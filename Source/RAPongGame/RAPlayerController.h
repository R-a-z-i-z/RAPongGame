// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RAPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class RAPONGGAME_API ARAPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	ARAPlayerController();

	UPROPERTY(EditAnywhere, Category = HUD)
	TSubclassOf<class URAHUD> WBP_HUD;

	class URAHUD* HUDObj;

protected:
	//Called when the game starts or when spawned 
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;
	
};
