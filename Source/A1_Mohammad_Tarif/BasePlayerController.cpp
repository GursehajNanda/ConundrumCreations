// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePlayerController.h"

void ABasePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (InputComponent)
	{
		FInputActionBinding& ToggleSafeZoneMode = InputComponent->BindAction("ToggleSafeZoneMode", IE_Pressed, this, &ABasePlayerController::ToggleSafeZoneMode); ToggleSafeZoneMode.bExecuteWhenPaused = true;
		FInputActionBinding& ToggleSafeZoneRatio = InputComponent->BindAction("ToggleSafeZoneRatio", IE_Pressed, this, &ABasePlayerController::ToggleSafeZoneRatio); ToggleSafeZoneRatio.bExecuteWhenPaused = true;
	}
}

void ABasePlayerController::ToggleSafeZoneMode()
{
	/*static bool TitleMode = true;
	FString command = FString::Printf(TEXT("r.DebugSafeZone.Mode %s"), TitleMode ? "1" : "0");
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Black, command);
	this->ConsoleCommand(*command);
	TitleMode = !TitleMode;*/
}

void ABasePlayerController::ToggleSafeZoneRatio()
{
	/*static bool TitleRatios = true;
	FString command = FString::Printf(TEXT("r.DebugSafeZone.TitleRatio %f"), TitleRatios ? 0.8 : 0.9);
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Black, command);
	this->ConsoleCommand(*command);
	TitleRatios = !TitleRatios;*/
}

