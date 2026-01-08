// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShipController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

// Sets default values
AShipController::AShipController()
{
	// Set this actor to call Tick() every frame
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AShipController::BeginPlay()
{
	Super::BeginPlay();

	// Load track data from data table
	LoadTrackData();

	// Auto-start playback for testing
	if (TrackData.Num() > 0 && ShipActor)
	{
		bIsPlaying = true;
		UE_LOG(LogTemp, Warning, TEXT("Ship track loaded with %d points. Auto-starting playback."), TrackData.Num());
	}
}

// Called every frame
void AShipController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update ship position if playing
	if (bIsPlaying && ShipActor && TrackData.Num() > 0)
	{
		// Update current time
		CurrentTime += DeltaTime * PlaybackSpeed;

		// Update ship transform
		UpdateShipTransform();
	}
}

// Toggle playback on/off
void AShipController::TogglePlayback()
{
	bIsPlaying = !bIsPlaying;
	UE_LOG(LogTemp, Warning, TEXT("Ship playback: %s"), bIsPlaying ? TEXT("Playing") : TEXT("Paused"));
}

// Reset playback to beginning
void AShipController::ResetPlayback()
{
	CurrentTime = 0.0f;
	CurrentTrackIndex = 0;
	UE_LOG(LogTemp, Warning, TEXT("Ship playback reset"));
}

// Get current ship information for display
bool AShipController::GetCurrentShipInfo(FString& OutMMSI, float& OutSOG, float& OutCOG, float& OutHeading, FString& OutTime, double& OutLatitude, double& OutLongitude)
{
	if (TrackData.Num() == 0 || CurrentTrackIndex < 0 || CurrentTrackIndex >= TrackData.Num())
	{
		return false;
	}

	// Get current track point data
	const FShipTrackData& CurrentPoint = TrackData[CurrentTrackIndex];

	OutMMSI = CurrentPoint.MMSI;
	OutSOG = CurrentPoint.SOG;
	OutCOG = CurrentPoint.COG;
	OutHeading = CurrentPoint.Heading;
	OutTime = CurrentPoint.Time;
	OutLatitude = CurrentPoint.Latitude;
	OutLongitude = CurrentPoint.Longitude;

	return true;
}

// Set selection state and update visual feedback
void AShipController::SetSelected(bool bSelected)
{
	bIsSelected = bSelected;

	// Update ship actor's render custom depth for outline effect
	if (ShipActor)
	{
		TArray<UActorComponent*> Components;
		ShipActor->GetComponents(UPrimitiveComponent::StaticClass(), Components);

		for (UActorComponent* Component : Components)
		{
			UPrimitiveComponent* PrimComp = Cast<UPrimitiveComponent>(Component);
			if (PrimComp)
			{
				PrimComp->SetRenderCustomDepth(bSelected);
				if (bSelected)
				{
					PrimComp->SetCustomDepthStencilValue(252); // Highlight color ID
				}
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Ship selection state: %s"), bSelected ? TEXT("Selected") : TEXT("Deselected"));
}

// Load track data from data table
void AShipController::LoadTrackData()
{
	TrackData.Empty();

	if (!ShipTrackDataTable)
	{
		UE_LOG(LogTemp, Error, TEXT("ShipTrackDataTable is not set! Please assign it in the editor."));
		return;
	}

	// Get all row names
	TArray<FName> RowNames = ShipTrackDataTable->GetRowNames();
	TotalTrackPoints = RowNames.Num();

	if (TotalTrackPoints == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("ShipTrackDataTable is empty!"));
		return;
	}

	// Load all rows
	for (const FName& RowName : RowNames)
	{
		FShipTrackData* RowData = ShipTrackDataTable->FindRow<FShipTrackData>(RowName, TEXT(""));
		if (RowData)
		{
			TrackData.Add(*RowData);
		}
	}

	// Sort by TimeInSeconds to ensure correct order
	TrackData.Sort([](const FShipTrackData& A, const FShipTrackData& B) {
		return A.TimeInSeconds < B.TimeInSeconds;
	});

	if (TrackData.Num() > 0)
	{
		// Set origin to first point
		OriginLatitude = TrackData[0].Latitude;
		OriginLongitude = TrackData[0].Longitude;

		UE_LOG(LogTemp, Warning, TEXT("Loaded %d track points. Origin: Lat=%f, Lon=%f"),
			TrackData.Num(), OriginLatitude, OriginLongitude);
	}
}

// Convert lat/lon to local UE coordinates
FVector AShipController::ConvertLatLonToLocal(double Latitude, double Longitude) const
{
	// Calculate offset from origin
	double DeltaLat = Latitude - OriginLatitude;
	double DeltaLon = Longitude - OriginLongitude;

	// Convert to meters (approximate)
	// At mid-latitudes: 1 degree lat ~ 111km, 1 degree lon ~ 111km * cos(lat)
	double MetersPerDegreeLat = 111320.0; // meters
	double MetersPerDegreeLon = 111320.0 * FMath::Cos(FMath::DegreesToRadians(OriginLatitude));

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
void AShipController::UpdateShipTransform()
{
	if (TrackData.Num() < 2)
		return;

	// Find current track segment
	int32 NextIndex = 0;
	for (int32 i = 0; i < TrackData.Num(); ++i)
	{
		if (TrackData[i].TimeInSeconds > CurrentTime)
		{
			NextIndex = i;
			break;
		}
	}

	// Handle end of track
	if (NextIndex == 0)
	{
		// Past the end, loop back
		CurrentTime = TrackData[0].TimeInSeconds;
		NextIndex = 1;
	}

	int32 PrevIndex = FMath::Max(0, NextIndex - 1);
	CurrentTrackIndex = PrevIndex;

	// Get previous and next track points
	const FShipTrackData& PrevPoint = TrackData[PrevIndex];
	const FShipTrackData& NextPoint = TrackData[NextIndex];

	// Calculate interpolation factor
	float TimeDiff = NextPoint.TimeInSeconds - PrevPoint.TimeInSeconds;
	float Alpha = 0.0f;
	if (TimeDiff > 0.0f)
	{
		Alpha = FMath::Clamp((CurrentTime - PrevPoint.TimeInSeconds) / TimeDiff, 0.0f, 1.0f);
	}

	// Interpolate latitude and longitude
	double InterpLat = FMath::Lerp(PrevPoint.Latitude, NextPoint.Latitude, Alpha);
	double InterpLon = FMath::Lerp(PrevPoint.Longitude, NextPoint.Longitude, Alpha);

	// Convert to local position
	FVector LocalPosition = ConvertLatLonToLocal(InterpLat, InterpLon);

	// Interpolate heading
	float InterpHeading = FMath::Lerp(PrevPoint.Heading, NextPoint.Heading, Alpha);

	// Create rotation from heading (heading 0 = North = +X in UE)
	// UE uses: Yaw 0 = +X, Yaw 90 = +Y
	// AIS Heading: 0 = North, 90 = East
	FRotator ShipRotation(0.0f, InterpHeading, 0.0f);

	// Update ship actor
	if (ShipActor)
	{
		ShipActor->SetActorLocation(LocalPosition);
		ShipActor->SetActorRotation(ShipRotation);
	}
}
