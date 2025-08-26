// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ControllerDisconnectedWidget.h"
#include "MyGameInstance.generated.h"

UCLASS()
class A1_MOHAMMAD_TARIF_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()

	FTSTicker::FDelegateHandle TickDelegateHandle;
	int32 ActiveControllerId = -1;

	bool bDidControllerDisconnectPauseGame = false;

	UPROPERTY()
	class UControllerDisconnectedWidget* ControllerDisconnectedWidget;

	UPROPERTY(EditAnywhere, Category = "Controller Disconnected Widget") 
	TSubclassOf<class UControllerDisconnectedWidget> ControllerDisconnectedWidgetClass;

	//void HandleControllerConnectionChange(bool bConnected, FPlatformUserId UserID, int32 ControllerID);
	UFUNCTION()
	void OnControllerChanged(EInputDeviceConnectionState connectionState, FPlatformUserId userID, FInputDeviceId inputDeviceID);

public:
	
	static const int32 MAX_CONTROLLERS = 4;

	virtual void Init() override;
	virtual void Shutdown() override;

	bool Tick(float DeltaSeconds);

	void SetActiveControllerID(int32 ControllerID); 
	int32 GetActiveControllerID();

	UFUNCTION()
	virtual void BeginLoadingScreen(const FString& MapName); 
	UFUNCTION()
	virtual void EndLoadingScreen(UWorld* InLoadedworld);


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	FVector PlayerLocation =  FVector(570.0, - 370.0,96.0);
	
};
