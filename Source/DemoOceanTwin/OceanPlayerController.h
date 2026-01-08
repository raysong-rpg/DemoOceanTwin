// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "OceanPlayerController.generated.h"

class AShipController;
class UShipInfoWidget;

/**
 * Custom player controller for handling ship selection and interaction
 */
UCLASS()
class DEMOOCEANTWIN_API AOceanPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AOceanPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;

public:
	// Handle mouse click for ship selection
	void OnLeftMouseClick();

	// Handle right mouse button for camera rotation
	void OnRightMousePressed();
	void OnRightMouseReleased();

	// Currently selected ship controller
	UPROPERTY(BlueprintReadOnly, Category = "Ship Selection")
	AShipController* SelectedShipController = nullptr;

	// Instance of the ship info widget
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UUserWidget* ShipInfoWidgetInstance = nullptr;

	// Enable/disable ship info widget (can be toggled in editor)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	bool bEnableShipInfoWidget = true;

	// Select a ship and show its info
	UFUNCTION(BlueprintCallable, Category = "Ship Selection")
	void SelectShip(AShipController* ShipController);

	// Deselect current ship and hide info
	UFUNCTION(BlueprintCallable, Category = "Ship Selection")
	void DeselectShip();

	// Camera rotation sensitivity
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float CameraRotationSensitivity = 1.0f;

private:
	// Perform line trace to detect ship click
	bool TraceForShip(FHitResult& OutHit);

	// Track if right mouse button is held down
	bool bIsRightMouseDown = false;
};
