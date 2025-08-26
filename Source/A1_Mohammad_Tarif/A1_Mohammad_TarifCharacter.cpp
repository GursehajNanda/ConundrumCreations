// Copyright Epic Games, Inc. All Rights Reserved.

#include "A1_Mohammad_TarifCharacter.h"
#include "A1_Mohammad_TarifProjectile.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h" 
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "AchievementSubSystem.h"


//////////////////////////////////////////////////////////////////////////
// AA1_Mohammad_TarifCharacter

AA1_Mohammad_TarifCharacter::AA1_Mohammad_TarifCharacter()
{
	// Character doesnt have a rifle at start
	bHasRifle = false;
	
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
		
	// Create a CameraComponent	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f)); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create a mesh component that will be used when being viewed from a '1st person' view (when controlling this pawn)
	Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
	Mesh1P->SetOnlyOwnerSee(true);
	Mesh1P->SetupAttachment(FirstPersonCameraComponent);
	Mesh1P->bCastDynamicShadow = false;
	Mesh1P->CastShadow = false;
	//Mesh1P->SetRelativeRotation(FRotator(0.9f, -19.19f, 5.2f));
	Mesh1P->SetRelativeLocation(FVector(-30.f, 0.f, -150.f));

}

void AA1_Mohammad_TarifCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(Timer, this, &AA1_Mohammad_TarifCharacter::UpdateTimer, 1.0f, true, 0.0f);

	

}

//////////////////////////////////////////////////////////////////////////// Input

void AA1_Mohammad_TarifCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	//Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AA1_Mohammad_TarifCharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		//Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AA1_Mohammad_TarifCharacter::Move);

		//Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AA1_Mohammad_TarifCharacter::Look);

		//Pausing
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Completed, this, &AA1_Mohammad_TarifCharacter::Pause);

		//Pausing
		EnhancedInputComponent->BindAction(BackAction, ETriggerEvent::Completed, this, &AA1_Mohammad_TarifCharacter::Back);

		//Options
		EnhancedInputComponent->BindAction(OptionsBackAction, ETriggerEvent::Completed, this, &AA1_Mohammad_TarifCharacter::OptionsBack);
		
		
		EnhancedInputComponent->BindAction(BackActionRight, ETriggerEvent::Completed, this, &AA1_Mohammad_TarifCharacter::BackRight);
		EnhancedInputComponent->BindAction(BackActionBottom, ETriggerEvent::Completed, this, &AA1_Mohammad_TarifCharacter::BackBottom);
	
	
	}
}

void AA1_Mohammad_TarifCharacter::Jump() 
{
	ACharacter::Jump();
	StayStillTimeCounter = 0;
}


void AA1_Mohammad_TarifCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add movement 
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}

	UnlockAchievement("Move");
	StayStillTimeCounter = 0;
}

void AA1_Mohammad_TarifCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X * LookXSensitivity);
		AddControllerPitchInput(LookAxisVector.Y * LookYSensitivity);
	}
}

void AA1_Mohammad_TarifCharacter::Pause() 
{
	UnlockAchievement("Pause");

	if (!UGameplayStatics::IsGamePaused(GetWorld())) // NOT PAUSED
	{
		if (PauseMenuWidgetClass)
		{
			// Create an instance of the Pause Menu Widget
			PauseMenuWidget = CreateWidget<UUserWidget>(GetWorld(), PauseMenuWidgetClass);

			if (PauseMenuWidget)
			{
				UGameplayStatics::SetGamePaused(GetWorld(), true); //true = paused, false = resume. 
				PauseMenuWidget->AddToViewport();

				// Game and UI so we can pause and unpause while the pause menu is up
				FInputModeGameAndUI InputMode;
				APlayerController* PC = Cast<APlayerController>(GetController()); PC->SetInputMode(InputMode);
			}
			else
			{
				GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ADemoCharacter Pause: PauseMenuWidget not valid!!!"));
			}
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ADemoCharacter does not have PauseMenuWidgetClass set!!!"));
		}
	}
	else // PAUSED
	{
		if (PauseMenuWidget)
		{
			UGameplayStatics::SetGamePaused(GetWorld(), false); //true = paused, false = resume.
			PauseMenuWidget->RemoveFromParent();

			// Game Input Mode Only
			FInputModeGameOnly InputMode;
			APlayerController* PC = Cast<APlayerController>(GetController());
			PC->SetInputMode(InputMode);
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ADemoCharacter Pause: PauseMenuWidget not valid!!!"));
		}
	}

}

void AA1_Mohammad_TarifCharacter::Back()
{
	if (UGameplayStatics::IsGamePaused(GetWorld()) && OptionsMenuWidget == NULL) // PAUSED
	{

		UGameplayStatics::SetGamePaused(GetWorld(), false); //true = paused, false = resume.
		if (PauseMenuWidget)
		{
			PauseMenuWidget->RemoveFromParent();
		}

		// Game Input Mode Only
		FInputModeGameOnly InputMode;
		APlayerController* PC = Cast<APlayerController>(GetController());
		PC->SetInputMode(InputMode);
		
	}
}

void AA1_Mohammad_TarifCharacter::BackRight()
{
	//GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Red, TEXT("BackRight"));
#if PLATFORM_WINDOWS
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("you are on WINDOWS"));
#elif PLATFORM_PS5
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("you are on PS5"));
#elif PLATFORM_SWITCH
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("you are on SWITCH"));
	return;
#else
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Platform not recognized"));
#endif
	Back();
}

void AA1_Mohammad_TarifCharacter::BackBottom()
{
	//GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Red, TEXT("BackRight"));
#if PLATFORM_WINDOWS
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("you are on WINDOWS"));
	return
#elif PLATFORM_PS5
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("you are on PS5"));
	return;
#elif PLATFORM_SWITCH
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("you are on SWITCH"));
#else
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Platform not recognized"));
#endif
	Back();
}

void AA1_Mohammad_TarifCharacter::OptionsBack()
{
	if (UGameplayStatics::IsGamePaused(GetWorld())) // PAUSED
	{

		if (OptionsMenuWidget)
		{
			OptionsMenuWidget->RemoveFromParent();
			OptionsMenuWidget = NULL;
			UGameplayStatics::SetGamePaused(GetWorld(), false); //true = paused, false = resume.
			Pause();
		}

	}
}

void AA1_Mohammad_TarifCharacter::SetHasRifle(bool bNewHasRifle)
{
	bHasRifle = bNewHasRifle;
}

bool AA1_Mohammad_TarifCharacter::GetHasRifle()
{
	return bHasRifle;
}

void AA1_Mohammad_TarifCharacter::UpdateTimer()
{
	TimeInSeconds++;
}

void AA1_Mohammad_TarifCharacter::UnlockAchievement(FName AchievementName)
{
	UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld());
	UAchievementSubSystem* AchievementSybsystem = GameInstance->GetSubsystem<UAchievementSubSystem>();

	if (AchievementSybsystem->AchievementExists(AchievementName))
	{
		AchievementSybsystem->Unlock(AchievementName);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("The following Achievement does not exist: %s"), *AchievementName.ToString()));
	}
}

void AA1_Mohammad_TarifCharacter::Tick(float DeltaTime) 
{
	Super::Tick(DeltaTime);
	if (StayStillAchievementUnlocked == false)
	{
		StayStillTimeCounter += DeltaTime;
		if (StayStillTimeCounter > StayStillAchievementTime)
		{
			UnlockAchievement("Still"); 
			StayStillAchievementUnlocked = true;
		}
	}
}
