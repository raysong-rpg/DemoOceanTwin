// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ShipTrackData.generated.h"

/**
 * Structure representing a single ship track data point from AIS
 * Matches the CSV format: Time, TimeInSeconds, Latitude, Longitude, SOG, COG, Heading
 */
USTRUCT(BlueprintType)
struct FShipTrackData : public FTableRowBase
{
	GENERATED_BODY()

public:
	// Ship MMSI (Maritime Mobile Service Identity)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	FString MMSI;

	// Time in HH:MM:SS format
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	FString Time;

	// Time in seconds since start
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	float TimeInSeconds;

	// Latitude in degrees (high precision)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	double Latitude;

	// Longitude in degrees (high precision)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	double Longitude;

	// Speed Over Ground in knots
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	float SOG;

	// Course Over Ground in degrees
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	float COG;

	// Heading in degrees
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship Track")
	float Heading;

	FShipTrackData()
		: MMSI(TEXT(""))
		, Time(TEXT(""))
		, TimeInSeconds(0.0f)
		, Latitude(0.0)
		, Longitude(0.0)
		, SOG(0.0f)
		, COG(0.0f)
		, Heading(0.0f)
	{
	}
};
