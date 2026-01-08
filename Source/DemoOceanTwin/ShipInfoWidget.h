// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Components/VerticalBox.h"
#include "ShipInfoWidget.generated.h"

class AShipController;

/**
 * Widget for displaying ship information
 * This widget is created entirely in C++ using Slate/UMG components
 */
UCLASS()
class DEMOOCEANTWIN_API UShipInfoWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Set the ship controller to display info for
	UFUNCTION(BlueprintCallable, Category = "Ship Info")
	void SetShipController(AShipController* InShipController);

protected:
	// Build the UI in C++
	virtual TSharedRef<SWidget> RebuildWidget() override;

	// Reference to the ship controller
	UPROPERTY(BlueprintReadOnly, Category = "Ship Info")
	AShipController* ShipController = nullptr;

	// UI Text Blocks (created dynamically)
	UPROPERTY()
	UTextBlock* MMSIText = nullptr;

	UPROPERTY()
	UTextBlock* SOGText = nullptr;

	UPROPERTY()
	UTextBlock* COGText = nullptr;

	UPROPERTY()
	UTextBlock* HeadingText = nullptr;

	UPROPERTY()
	UTextBlock* TimeText = nullptr;

	UPROPERTY()
	UTextBlock* PositionText = nullptr;

	// Close button
	UPROPERTY()
	class UButton* CloseButton = nullptr;

	// Update UI with ship data
	void UpdateShipData();

	// Handle close button click
	UFUNCTION()
	void OnCloseButtonClicked();
};
