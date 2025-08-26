// Copyright Epic Games, Inc. All Rights Reserved.

#include "A1_Mohammad_TarifGameMode.h"
#include "A1_Mohammad_TarifCharacter.h"
#include "MainPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "MyGameInstance.h"
#include "UObject/ConstructorHelpers.h"

AA1_Mohammad_TarifGameMode::AA1_Mohammad_TarifGameMode()
	: Super()
{

	DefaultPawnClass = AA1_Mohammad_TarifCharacter::StaticClass();
	PlayerControllerClass = AMainPlayerController::StaticClass();

}

void AA1_Mohammad_TarifGameMode::BeginPlay()
{
	UMyGameInstance* GameInctanceRef = Cast<UMyGameInstance>(UGameplayStatics::GetGameInstance(this));

	if (GameInctanceRef)
	{
		if (GameInctanceRef->GetActiveControllerID() > -1)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.2f, FColor::Green, TEXT("CreatePlayer"));
			APlayerController* PC = UGameplayStatics::CreatePlayer(this, GameInctanceRef->GetActiveControllerID());

			FInputModeGameOnly InputMode;
			PC->SetInputMode(InputMode);
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(1, 5, FColor::Green, TEXT("Controller ID not set"));
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(1, 5, FColor::Green, TEXT("GameInstance not set"));
	}
}
