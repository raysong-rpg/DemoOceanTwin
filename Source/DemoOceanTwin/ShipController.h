// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataTable.h"
#include "ShipTrackData.h"
#include "ShipController.generated.h"

UCLASS()
class DEMOOCEANTWIN_API AShipController : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AShipController();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Function to toggle playback
	UFUNCTION(BlueprintCallable, Category = "Ship Playback")
	void TogglePlayback();

	// Function to reset playback
	UFUNCTION(BlueprintCallable, Category = "Ship Playback")
	void ResetPlayback();

	// Get current ship information for display
	UFUNCTION(BlueprintCallable, Category = "Ship Info")
	bool GetCurrentShipInfo(FString& OutMMSI, float& OutSOG, float& OutCOG, float& OutHeading, FString& OutTime, double& OutLatitude, double& OutLongitude);

	// Reference to the ship actor
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Setup")
	AActor* ShipActor = nullptr;

	// Reference to the ship track data table
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Setup")
	UDataTable* ShipTrackDataTable = nullptr;

	// Playback control
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Playback")
	bool bIsPlaying = false;

	// Playback speed multiplier (1.0 = real-time, 2.0 = 2x speed)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Playback", meta = (ClampMin = "0.1", ClampMax = "10.0"))
	float PlaybackSpeed = 1.0f;

	// Scale factor for converting lat/lon distance to UE units (cm)
	// Default: 100000 means 1 degree ~ 100km ~ 10000000cm
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Setup", meta = (ClampMin = "1000.0", ClampMax = "10000000.0"))
	float CoordinateScale = 10000000.0f;

	// Sea level Z height in UE world coordinates (cm)
	// Default: 1000 cm = 10 meters
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Setup")
	float SeaLevelHeight = 1000.0f;

	// Display current playback info
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship Playback")
	float CurrentTime = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship Playback")
	int32 CurrentTrackIndex = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship Playback")
	int32 TotalTrackPoints = 0;

	// Selection highlight
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Selection")
	bool bIsSelected = false;

	// Set selection state and update visual feedback
	UFUNCTION(BlueprintCallable, Category = "Ship Selection")
	void SetSelected(bool bSelected);

private:
	// Loaded track data
	TArray<FShipTrackData> TrackData;

	// Origin coordinates for coordinate conversion
	double OriginLatitude = 0.0;
	double OriginLongitude = 0.0;

	// Helper function to load track data from data table
	void LoadTrackData();

	// Convert lat/lon to local UE coordinates
	FVector ConvertLatLonToLocal(double Latitude, double Longitude) const;

	// Update ship transform based on current time
	void UpdateShipTransform();
};
