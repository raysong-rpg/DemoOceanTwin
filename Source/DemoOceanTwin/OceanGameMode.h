// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OceanGameMode.generated.h"

/**
 * OceanGameMode - 简单的GameMode，设置CustomPawn为默认Pawn
 */
UCLASS()
class DEMOOCEANTWIN_API AOceanGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOceanGameMode();
};
