// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataTable.h"
#include "ShipTrackData.h"
#include "MultiShipController.generated.h"

/**
 * Configuration for a single ship
 */
USTRUCT(BlueprintType)
struct FShipConfig
{
	GENERATED_BODY()

	// Ship identifier (MMSI)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Config")
	FString ShipMMSI;

	// Reference to the ship actor
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Config")
	AActor* ShipActor = nullptr;

	// Reference to the ship track data table
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Config")
	UDataTable* ShipTrackDataTable = nullptr;

	// Loaded track data (runtime)
	TArray<FShipTrackData> TrackData;

	// Current playback time for this ship
	float CurrentTime = 0.0f;

	// Current track index
	int32 CurrentTrackIndex = 0;

	// Origin coordinates for this ship
	double OriginLatitude = 0.0;
	double OriginLongitude = 0.0;
};

/**
 * Multi-ship controller that manages multiple ship trajectories
 */
UCLASS()
class DEMOOCEANTWIN_API AMultiShipController : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMultiShipController();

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

	// Array of ship configurations
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Setup")
	TArray<FShipConfig> Ships;

	// Playback control
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Playback")
	bool bIsPlaying = false;

	// Playback speed multiplier (1.0 = real-time, 2.0 = 2x speed)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Playback", meta = (ClampMin = "0.1", ClampMax = "10.0"))
	float PlaybackSpeed = 1.0f;

	// Sea level Z height in UE world coordinates (cm)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Setup")
	float SeaLevelHeight = 1000.0f;

	// Display current playback info
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship Playback")
	int32 TotalShips = 0;

private:
	// Helper function to load track data for a specific ship
	void LoadTrackDataForShip(FShipConfig& ShipConfig);

	// Convert lat/lon to local UE coordinates for a specific ship
	FVector ConvertLatLonToLocal(const FShipConfig& ShipConfig, double Latitude, double Longitude) const;

	// Update ship transform based on current time
	void UpdateShipTransform(FShipConfig& ShipConfig, float DeltaTime);
};
