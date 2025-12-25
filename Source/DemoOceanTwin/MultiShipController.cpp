// Copyright Epic Games, Inc. All Rights Reserved.

#include "MultiShipController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

// Sets default values
AMultiShipController::AMultiShipController()
{
	// Set this actor to call Tick() every frame
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMultiShipController::BeginPlay()
{
	Super::BeginPlay();

	// Load track data for all ships
	TotalShips = Ships.Num();

	for (FShipConfig& Ship : Ships)
	{
		LoadTrackDataForShip(Ship);
	}

	// Auto-start playback if we have ships
	if (TotalShips > 0)
	{
		bIsPlaying = true;
		UE_LOG(LogTemp, Warning, TEXT("MultiShipController: Loaded %d ships. Auto-starting playback."), TotalShips);
	}
}

// Called every frame
void AMultiShipController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update all ships if playing
	if (bIsPlaying)
	{
		for (FShipConfig& Ship : Ships)
		{
			if (Ship.ShipActor && Ship.TrackData.Num() > 0)
			{
				UpdateShipTransform(Ship, DeltaTime);
			}
		}
	}
}

// Toggle playback on/off
void AMultiShipController::TogglePlayback()
{
	bIsPlaying = !bIsPlaying;
	UE_LOG(LogTemp, Warning, TEXT("MultiShipController playback: %s"), bIsPlaying ? TEXT("Playing") : TEXT("Paused"));
}

// Reset playback to beginning
void AMultiShipController::ResetPlayback()
{
	for (FShipConfig& Ship : Ships)
	{
		Ship.CurrentTime = 0.0f;
		Ship.CurrentTrackIndex = 0;
	}
	UE_LOG(LogTemp, Warning, TEXT("MultiShipController playback reset"));
}

// Load track data for a specific ship
void AMultiShipController::LoadTrackDataForShip(FShipConfig& ShipConfig)
{
	ShipConfig.TrackData.Empty();

	if (!ShipConfig.ShipTrackDataTable)
	{
		UE_LOG(LogTemp, Error, TEXT("Ship %s: ShipTrackDataTable is not set!"), *ShipConfig.ShipMMSI);
		return;
	}

	// Get all row names
	TArray<FName> RowNames = ShipConfig.ShipTrackDataTable->GetRowNames();
	int32 TotalPoints = RowNames.Num();

	if (TotalPoints == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Ship %s: ShipTrackDataTable is empty!"), *ShipConfig.ShipMMSI);
		return;
	}

	// Load all rows
	for (const FName& RowName : RowNames)
	{
		FShipTrackData* RowData = ShipConfig.ShipTrackDataTable->FindRow<FShipTrackData>(RowName, TEXT(""));
		if (RowData)
		{
			ShipConfig.TrackData.Add(*RowData);
		}
	}

	// Sort by TimeInSeconds to ensure correct order
	ShipConfig.TrackData.Sort([](const FShipTrackData& A, const FShipTrackData& B) {
		return A.TimeInSeconds < B.TimeInSeconds;
	});

	if (ShipConfig.TrackData.Num() > 0)
	{
		// Set origin to first point
		ShipConfig.OriginLatitude = ShipConfig.TrackData[0].Latitude;
		ShipConfig.OriginLongitude = ShipConfig.TrackData[0].Longitude;

		UE_LOG(LogTemp, Warning, TEXT("Ship %s: Loaded %d track points. Origin: Lat=%f, Lon=%f"),
			*ShipConfig.ShipMMSI, ShipConfig.TrackData.Num(), ShipConfig.OriginLatitude, ShipConfig.OriginLongitude);
	}
}

// Convert lat/lon to local UE coordinates for a specific ship
FVector AMultiShipController::ConvertLatLonToLocal(const FShipConfig& ShipConfig, double Latitude, double Longitude) const
{
	// Calculate offset from origin
	double DeltaLat = Latitude - ShipConfig.OriginLatitude;
	double DeltaLon = Longitude - ShipConfig.OriginLongitude;

	// Convert to meters (approximate)
	// At mid-latitudes: 1 degree lat ~ 111km, 1 degree lon ~ 111km * cos(lat)
	double MetersPerDegreeLat = 111320.0; // meters
	double MetersPerDegreeLon = 111320.0 * FMath::Cos(FMath::DegreesToRadians(ShipConfig.OriginLatitude));

	// Calculate position in meters
	double NorthMeters = DeltaLat * MetersPerDegreeLat;
	double EastMeters = DeltaLon * MetersPerDegreeLon;

	// Convert to UE coordinates (X=Forward/North, Y=Right/East, Z=Up)
	// Scale to cm (UE units)
	FVector LocalPosition;
	LocalPosition.X = NorthMeters * 100.0;  // North -> X (cm)
	LocalPosition.Y = EastMeters * 100.0;   // East -> Y (cm)
	LocalPosition.Z = SeaLevelHeight;       // Sea level height (configurable)

	return LocalPosition;
}

// Update ship transform based on current time
void AMultiShipController::UpdateShipTransform(FShipConfig& ShipConfig, float DeltaTime)
{
	if (ShipConfig.TrackData.Num() < 2)
		return;

	// Update current time
	ShipConfig.CurrentTime += DeltaTime * PlaybackSpeed;

	// Find current track segment
	int32 NextIndex = 0;
	for (int32 i = 0; i < ShipConfig.TrackData.Num(); ++i)
	{
		if (ShipConfig.TrackData[i].TimeInSeconds > ShipConfig.CurrentTime)
		{
			NextIndex = i;
			break;
		}
	}

	// Handle end of track
	if (NextIndex == 0)
	{
		// Past the end, loop back
		ShipConfig.CurrentTime = ShipConfig.TrackData[0].TimeInSeconds;
		NextIndex = 1;
	}

	int32 PrevIndex = FMath::Max(0, NextIndex - 1);
	ShipConfig.CurrentTrackIndex = PrevIndex;

	// Get previous and next track points
	const FShipTrackData& PrevPoint = ShipConfig.TrackData[PrevIndex];
	const FShipTrackData& NextPoint = ShipConfig.TrackData[NextIndex];

	// Calculate interpolation factor
	float TimeDiff = NextPoint.TimeInSeconds - PrevPoint.TimeInSeconds;
	float Alpha = 0.0f;
	if (TimeDiff > 0.0f)
	{
		Alpha = FMath::Clamp((ShipConfig.CurrentTime - PrevPoint.TimeInSeconds) / TimeDiff, 0.0f, 1.0f);
	}

	// Interpolate latitude and longitude
	double InterpLat = FMath::Lerp(PrevPoint.Latitude, NextPoint.Latitude, Alpha);
	double InterpLon = FMath::Lerp(PrevPoint.Longitude, NextPoint.Longitude, Alpha);

	// Convert to local position
	FVector LocalPosition = ConvertLatLonToLocal(ShipConfig, InterpLat, InterpLon);

	// Interpolate heading
	float InterpHeading = FMath::Lerp(PrevPoint.Heading, NextPoint.Heading, Alpha);

	// Create rotation from heading (heading 0 = North = +X in UE)
	// UE uses: Yaw 0 = +X, Yaw 90 = +Y
	// AIS Heading: 0 = North, 90 = East
	FRotator ShipRotation(0.0f, InterpHeading, 0.0f);

	// Update ship actor
	if (ShipConfig.ShipActor)
	{
		ShipConfig.ShipActor->SetActorLocation(LocalPosition);
		ShipConfig.ShipActor->SetActorRotation(ShipRotation);
	}
}
