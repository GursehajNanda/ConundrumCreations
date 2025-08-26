// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameInstance.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "Kismet/GameplayStatics.h" 
#include "MyBlueprintFunctionLibrary.h" 
#include "Movieplayer.h"
#include "CustomGameViewportClient.h"

void UMyGameInstance::Init()
{
	Super::Init();

	FTickerDelegate TickDelegate = FTickerDelegate::CreateUObject(this, &UMyGameInstance::Tick);
	TickDelegateHandle = FTSTicker::GetCoreTicker().AddTicker(TickDelegate);

	//FCoreDelegates::OnControllerConnectionChange.AddUObject(this, &UMyGameInstance::HandleControllerConnectionChange);
	IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().AddUObject(this, &UMyGameInstance::OnControllerChanged);

	FCoreUObjectDelegates::PreLoadMap.AddUObject(this, &UMyGameInstance::BeginLoadingScreen); 
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UMyGameInstance::EndLoadingScreen);
}

void UMyGameInstance::Shutdown()
{
	Super::Shutdown();
	FTSTicker::GetCoreTicker().RemoveTicker(TickDelegateHandle);
}

bool UMyGameInstance::Tick(float DeltaTime)
{
	if (GEngine)
	{
		FString message = FString::Printf(TEXT("Active Controller ID: %d"), ActiveControllerId);
		GEngine->AddOnScreenDebugMessage(1, 0.2f, FColor::Green, *message);
	}
	return true;
}

void UMyGameInstance::SetActiveControllerID(int32 ControllerID)
{
	ActiveControllerId = ControllerID;
}

int32 UMyGameInstance::GetActiveControllerID()
{
	return ActiveControllerId;
}

void UMyGameInstance::OnControllerChanged(EInputDeviceConnectionState connectionState, FPlatformUserId userID, FInputDeviceId inputDeviceID)
{
	UE_LOG(LogTemp, Warning, TEXT("Controller changed!"));

	FString UserId_Text;

	if (userID == PLATFORMUSERID_NONE)
	{
		UserId_Text = TEXT("None");
	}
	else
	{
		UserId_Text = FString::Printf(TEXT("%d"), userID.GetInternalId());
	}

	if (connectionState == EInputDeviceConnectionState::Disconnected)
	{
		FString message = FString::Printf(TEXT("Controller connection changed - UserIdx: %d, UserID: %s, Disconnected"), inputDeviceID.GetId(), *UserId_Text); 
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, message);
	}
	else if (connectionState == EInputDeviceConnectionState::Connected)
	{
		FString message = FString::Printf(TEXT("Controller connection changed - UserIdx: % d, UserID : % s, Connected"), inputDeviceID.GetId(), *UserId_Text);
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, message);
	}


	if (GetActiveControllerID() == inputDeviceID.GetId())
	{
		if (APlayerController* ActivePC = UMyBlueprintFunctionLibrary::GetActivePlayerController(this))
		{
			if (connectionState == EInputDeviceConnectionState::Connected) // Our active controller connected
			{
				if (bDidControllerDisconnectPauseGame)
				{
					UGameplayStatics::SetGamePaused(this, false); 
					bDidControllerDisconnectPauseGame = false;
				}
				ControllerDisconnectedWidget->RemoveFromParent();
			}
			else // Our active controller disconnected
			{
				if (ControllerDisconnectedWidgetClass)
				{
					if (!UGameplayStatics::IsGamePaused(this))
					{
						bDidControllerDisconnectPauseGame = true;
						UGameplayStatics::SetGamePaused(this, true);
					}
					ControllerDisconnectedWidget = CreateWidget<UControllerDisconnectedWidget>(ActivePC, ControllerDisconnectedWidgetClass);
					ControllerDisconnectedWidget->AddToViewport();
				}
				else
				{
					GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("ControllerDisconnectedWidgetClass NOT set!"));
				}
			}
		}
	}
}

void UMyGameInstance::BeginLoadingScreen(const FString& InMapName)
{
	if (!IsRunningDedicatedServer())
	{
		// Fade in to black
		const UWorld* World = GetWorld();
		if (World)
		{
			UCustomGameViewportClient* GameViewportClient = Cast<UCustomGameViewportClient>(World->GetGameViewport());
			if (GameViewportClient)
			{
				GameViewportClient->Fade(true);
			}
		}


		if (InMapName.Contains("Screen"))
		{
			// We are loading a frontend screen, so no loading screen is required
		}
		else
		{
			// We are loading a gameplay screen so we should povide a loading screen 
			FLoadingScreenAttributes LoadingScreen;
			LoadingScreen.bAutoCompleteWhenLoadingCompletes = false;
			LoadingScreen.MoviePaths.Add(TEXT("SplashScreen"));

			GetMoviePlayer()->SetupLoadingScreen(LoadingScreen); 
			GetMoviePlayer()->PlayMovie();
		}
	}
}

void UMyGameInstance::EndLoadingScreen(UWorld* InLoadedWorld)
{
	// Fade out from black
	const UWorld* World = GetWorld();
	if (World)
	{
		UCustomGameViewportClient* GameViewportClient = Cast<UCustomGameViewportClient>(World->GetGameViewport());
		if (GameViewportClient)
		{
			GameViewportClient->Fade(false);
		}
	}
}