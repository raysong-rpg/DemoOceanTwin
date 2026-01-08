// Copyright Epic Games, Inc. All Rights Reserved.

#include "OceanPlayerController.h"
#include "ShipController.h"
#include "ShipInfoWidget.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"

AOceanPlayerController::AOceanPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
}

void AOceanPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Set input mode to ensure game receives input immediately
	// This fixes the "double-click" issue where first click was used for window focus
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	// Create ship info widget (pure C++ widget)
	if (bEnableShipInfoWidget)
	{
		ShipInfoWidgetInstance = CreateWidget<UShipInfoWidget>(this, UShipInfoWidget::StaticClass());
		if (ShipInfoWidgetInstance)
		{
			ShipInfoWidgetInstance->AddToViewport();
			ShipInfoWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void AOceanPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Bind mouse click
	if (InputComponent)
	{
		InputComponent->BindAction("LeftMouseClick", IE_Pressed, this, &AOceanPlayerController::OnLeftMouseClick);
		InputComponent->BindAction("RightMouseButton", IE_Pressed, this, &AOceanPlayerController::OnRightMousePressed);
		InputComponent->BindAction("RightMouseButton", IE_Released, this, &AOceanPlayerController::OnRightMouseReleased);
	}
}

void AOceanPlayerController::OnLeftMouseClick()
{
	UE_LOG(LogTemp, Warning, TEXT("=== OnLeftMouseClick() called ==="));

	FHitResult HitResult;

	if (TraceForShip(HitResult))
	{
		UE_LOG(LogTemp, Warning, TEXT("TraceForShip returned TRUE"));

		// Check if we hit a ship actor
		AActor* HitActor = HitResult.GetActor();

		if (HitActor)
		{
			UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"), *HitActor->GetName());
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("HitActor is NULL"));
		}

		if (HitActor)
		{
			// Find the ShipController that controls this actor
			TArray<AActor*> FoundControllers;
			UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShipController::StaticClass(), FoundControllers);

			UE_LOG(LogTemp, Warning, TEXT("Found %d ShipControllers"), FoundControllers.Num());

			for (AActor* Actor : FoundControllers)
			{
				AShipController* ShipController = Cast<AShipController>(Actor);
				if (ShipController && ShipController->ShipActor == HitActor)
				{
					UE_LOG(LogTemp, Warning, TEXT("Found matching ShipController!"));
					SelectShip(ShipController);
					return;
				}
			}

			UE_LOG(LogTemp, Warning, TEXT("No matching ShipController found for hit actor"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("TraceForShip returned FALSE"));
	}

	// If we didn't hit a ship, deselect
	UE_LOG(LogTemp, Warning, TEXT("Calling DeselectShip()"));
	DeselectShip();
}

bool AOceanPlayerController::TraceForShip(FHitResult& OutHit)
{
	// Get mouse cursor position
	FVector WorldLocation, WorldDirection;
	if (!DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
	{
		UE_LOG(LogTemp, Warning, TEXT("DeprojectMousePositionToWorld FAILED"));
		return false;
	}

	// Perform line trace
	FVector Start = WorldLocation;
	FVector End = Start + (WorldDirection * 1000000.0f); // 10km trace distance

	FCollisionQueryParams TraceParams;
	TraceParams.bTraceComplex = true;
	TraceParams.bReturnPhysicalMaterial = false;

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		OutHit,
		Start,
		End,
		ECC_Visibility,
		TraceParams
	);

	if (bHit)
	{
		UE_LOG(LogTemp, Warning, TEXT("LineTrace HIT at distance: %.2f"), OutHit.Distance);
	}

	return bHit;
}

void AOceanPlayerController::SelectShip(AShipController* ShipController)
{
	if (!ShipController)
		return;

	// Deselect previous ship
	if (SelectedShipController && SelectedShipController != ShipController)
	{
		SelectedShipController->SetSelected(false);
	}

	// Update selected ship
	SelectedShipController = ShipController;
	SelectedShipController->SetSelected(true);

	// Update widget with ship controller reference
	if (ShipInfoWidgetInstance)
	{
		// Cast to our specific widget type and call SetShipController
		UShipInfoWidget* ShipWidget = Cast<UShipInfoWidget>(ShipInfoWidgetInstance);
		if (ShipWidget)
		{
			ShipWidget->SetShipController(ShipController);
		}

		ShipInfoWidgetInstance->SetVisibility(ESlateVisibility::Visible);
	}

	UE_LOG(LogTemp, Log, TEXT("Ship selected"));
}

void AOceanPlayerController::DeselectShip()
{
	if (SelectedShipController)
	{
		SelectedShipController->SetSelected(false);
	}

	SelectedShipController = nullptr;

	// Hide widget
	if (ShipInfoWidgetInstance)
	{
		ShipInfoWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
	}

	UE_LOG(LogTemp, Log, TEXT("Ship deselected"));
}

void AOceanPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	// Only process camera rotation when right mouse is held down
	if (bIsRightMouseDown)
	{
		// Get mouse delta movement
		float MouseX, MouseY;
		GetInputMouseDelta(MouseX, MouseY);

		// Apply rotation based on mouse movement
		if (MouseX != 0.0f || MouseY != 0.0f)
		{
			// Add yaw (horizontal rotation)
			AddYawInput(MouseX * CameraRotationSensitivity);

			// Add pitch (vertical rotation)
			AddPitchInput(-MouseY * CameraRotationSensitivity);
		}
	}
}

void AOceanPlayerController::OnRightMousePressed()
{
	bIsRightMouseDown = true;

	// Hide cursor and capture mouse for camera rotation
	bShowMouseCursor = false;

	// Set input mode for camera control
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);

	UE_LOG(LogTemp, Log, TEXT("Right mouse pressed - Camera rotation enabled"));
}

void AOceanPlayerController::OnRightMouseReleased()
{
	bIsRightMouseDown = false;

	// Show cursor and release mouse
	bShowMouseCursor = true;

	// Restore input mode for UI interaction
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	UE_LOG(LogTemp, Log, TEXT("Right mouse released - Camera rotation disabled"));
}
